/*
 * return_capture.c — bounded all-path proof for return-address consumers.
 */
#include "return_capture.h"

#include "m68k_decoder.h"

#define RETURN_CAPTURE_MAX_NODES 96

typedef enum {
    PROOF_VISITING,
    PROOF_TRUE,
    PROOF_FALSE,
} ProofState;

typedef struct {
    uint32_t pc;
    ProofState state;
} ProofNode;

typedef struct {
    const GenesisRom *rom;
    ProofNode nodes[RETURN_CAPTURE_MAX_NODES];
    int node_count;
} ProofContext;

static bool is_return_pop(const M68KInstr *ins)
{
    if (ins->size != M68K_SIZE_L
            || ins->src_ea != ((EA_An_POST << 3) | 7))
        return false;

    if (ins->mnemonic == MN_MOVE || ins->mnemonic == MN_MOVEA)
        return true;

    /*
     * MOVEM.L (A7)+,<regs> consumes the return slot just as surely as
     * MOVE.L (A7)+,<reg>.  Puyo's collision helper uses the one-register
     * form (`movem.l (sp)+,d0`) on only one branch, so recognizing the
     * instruction here is also important for correctly rejecting the whole
     * helper as merely conditional.
     */
    return ins->mnemonic == MN_MOVEM
        && ((ins->words[0] >> 10) & 1) != 0
        && ins->words[1] != 0;
}

static bool invalid_before_return_pop(const M68KInstr *ins)
{
    /*
     * Once a routine grows the stack, a later (A7)+ may merely rebalance its
     * own frame. Calls and MOVEM have the same ambiguity, so do not prove
     * through them.
     */
    return ins->dst_ea == ((EA_An_PRE << 3) | 7) /* -(A7) destination */
        || ins->mnemonic == MN_PEA
        || ins->mnemonic == MN_LINK
        || ins->mnemonic == MN_MOVEM
        || m68k_is_call(ins);
}

/* Local change: after the return slot is popped, a path can take it back
 * with a read through -(A7) (MOVE.L -(SP),D0) and then RTS to the caller as
 * normal. The Revenge of Shinobi's sound driver does this at $078C4A, so its
 * "pop" at $078BFE is conditional. Returns true when some path from `pc`
 * reads through -(A7) before leaving the routine, or when the walk cannot be
 * completed within its bounds (unproven, so treated as a possible retake). */
static bool retake_reachable(const GenesisRom *rom, uint32_t pc,
                             uint32_t *seen, int *seen_count)
{
    for (int guard = 0; guard < 256; guard++) {
        for (int i = 0; i < *seen_count; i++)
            if (seen[i] == pc)
                return false;
        if (*seen_count >= RETURN_CAPTURE_MAX_NODES || pc + 1 >= rom->rom_size)
            return true;
        seen[(*seen_count)++] = pc;
        M68KInstr ins;
        if (!m68k_decode(rom, pc, &ins))
            return true;
        if (ins.src_ea == ((EA_An_PRE << 3) | 7)
                && (ins.mnemonic == MN_MOVE || ins.mnemonic == MN_MOVEA))
            return true;
        uint32_t fallthrough = pc + ins.byte_length;
        if (ins.mnemonic == MN_Bcc || ins.mnemonic == MN_DBcc) {
            if (ins.has_target && retake_reachable(rom, ins.target_addr, seen, seen_count))
                return true;
            pc = fallthrough;
            continue;
        }
        if (ins.mnemonic == MN_BRA) {
            if (!ins.has_target)
                return true;
            pc = ins.target_addr;
            continue;
        }
        if (m68k_is_terminator(&ins))
            return false;
        pc = fallthrough;
    }
    return true;
}

static bool prove_from(ProofContext *ctx, uint32_t pc)
{
    int node_index = -1;
    for (int i = 0; i < ctx->node_count; i++) {
        if (ctx->nodes[i].pc != pc)
            continue;
        if (ctx->nodes[i].state == PROOF_TRUE)
            return true;
        if (ctx->nodes[i].state == PROOF_FALSE)
            return false;
        /*
         * A path that cycles before consuming the return address is not
         * proven. Reject it conservatively instead of treating "visited" as
         * success.
         */
        return false;
    }

    if (ctx->node_count >= RETURN_CAPTURE_MAX_NODES
            || pc + 1 >= ctx->rom->rom_size)
        return false;

    node_index = ctx->node_count++;
    ctx->nodes[node_index].pc = pc;
    ctx->nodes[node_index].state = PROOF_VISITING;

    M68KInstr ins;
    bool result = false;
    if (!m68k_decode(ctx->rom, pc, &ins))
        goto done;

    if (is_return_pop(&ins)) {
        uint32_t seen[RETURN_CAPTURE_MAX_NODES];
        int seen_count = 0;
        result = !retake_reachable(ctx->rom, pc + ins.byte_length, seen, &seen_count);
        goto done;
    }
    if (invalid_before_return_pop(&ins))
        goto done;

    uint32_t fallthrough = pc + ins.byte_length;
    switch (ins.mnemonic) {
    case MN_Bcc:
    case MN_DBcc:
        if (ins.has_target)
            result = prove_from(ctx, ins.target_addr)
                  && prove_from(ctx, fallthrough);
        break;
    case MN_BRA:
        if (ins.has_target)
            result = prove_from(ctx, ins.target_addr);
        break;
    default:
        if (!m68k_is_terminator(&ins))
            result = prove_from(ctx, fallthrough);
        break;
    }

done:
    ctx->nodes[node_index].state = result ? PROOF_TRUE : PROOF_FALSE;
    return result;
}

bool m68k_return_capture_is_unconditional(const GenesisRom *rom, uint32_t start)
{
    if (!rom)
        return false;
    ProofContext ctx = {0};
    ctx.rom = rom;
    return prove_from(&ctx, start);
}
