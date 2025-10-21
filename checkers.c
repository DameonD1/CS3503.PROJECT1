#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "checkers.h"

/* Precomputed masks */
const uint64_t VALID_SQUARES = 0x55AA55AA55AA55AAULL;
const uint64_t FILE_A = 0x0101010101010101ULL;
const uint64_t FILE_H = 0x8080808080808080ULL;
const uint64_t RANK_0 = 0x00000000000000FFULL;
const uint64_t RANK_7 = 0xFF00000000000000ULL;

/* Utility */
int square_is_valid(int sq) {
    if (sq < 0 || sq > 63) return 0;
    return ((VALID_SQUARES >> sq) & 1ULL) != 0ULL;
}

int coords_to_sq(int r, int c) {
    if (r < 0 || r > 7 || c < 0 || c > 7) return -1;
    return r * 8 + c;
}

void sq_to_coords(int sq, int* r, int* c) {
    *r = sq / 8;
    *c = sq % 8;
}

int is_occupied(const GameState* g, int sq) {
    if (!square_is_valid(sq)) return 0;
    uint64_t bb = (1ULL << sq);
    uint64_t occ = g->p1 | g->p1k | g->p2 | g->p2k;
    return (occ & bb) != 0ULL;
}

static int belongs_to_player(const GameState* g, int player, int sq, int* is_king) {
    uint64_t bb = (1ULL << sq);
    if (player == 1) {
        if (g->p1k & bb) { if (is_king) *is_king = 1; return 1; }
        if (g->p1  & bb) { if (is_king) *is_king = 0; return 1; }
    } else {
        if (g->p2k & bb) { if (is_king) *is_king = 1; return 1; }
        if (g->p2  & bb) { if (is_king) *is_king = 0; return 1; }
    }
    return 0;
}

void init_start(GameState* g) {
    memset(g, 0, sizeof(*g));
    /* Standard checkers: top three rows (0,1,2) for Player 2; bottom three rows (5,6,7) for Player 1 on dark squares */
    for (int r = 0; r <= 2; ++r)
        for (int c = 0; c < 8; ++c)
            if (((r + c) & 1) == 1) g->p2 |= (1ULL << (r * 8 + c));
    for (int r = 5; r <= 7; ++r)
        for (int c = 0; c < 8; ++c)
            if (((r + c) & 1) == 1) g->p1 |= (1ULL << (r * 8 + c));
    g->turn = 1;
}

static char piece_char_at(const GameState* g, int sq) {
    uint64_t bb = (1ULL << sq);
    if (g->p1k & bb) return 'R'; /* red king */
    if (g->p1  & bb) return 'r';
    if (g->p2k & bb) return 'B'; /* black king */
    if (g->p2  & bb) return 'b';
    return ((VALID_SQUARES & bb) ? '.' : ' ');
}

void print_board(const GameState* g) {
    printf("\n    a   b   c   d   e   f   g   h\n");
    printf("  +---+---+---+---+---+---+---+---+\n");
    for (int r = 0; r < 8; ++r) {
        printf("%d |", 8 - r);
        for (int c = 0; c < 8; ++c) {
            int sq = r * 8 + c;
            char ch = piece_char_at(g, sq);
            printf(" %c |", ch);
        }
        printf(" %d\n", 8 - r);
        printf("  +---+---+---+---+---+---+---+---+\n");
    }
    printf("    a   b   c   d   e   f   g   h\n");
    printf("Turn: %s\n", (g->turn == 1 ? "Player 1 (Red)" : "Player 2 (Black)"));
}

/* Promotion rows: Player 1 promotes on row 0; Player 2 promotes on row 7 */
static void do_promotions(GameState* g) {
    uint64_t p1_promote = g->p1 & RANK_0;
    uint64_t p2_promote = g->p2 & RANK_7;
    if (p1_promote) { g->p1 &= ~p1_promote; g->p1k |= p1_promote; }
    if (p2_promote) { g->p2 &= ~p2_promote; g->p2k |= p2_promote; }
}

/* Apply a move: from_sq -> to_sq. Returns 1 if legal & applied, 0 otherwise.
   did_capture set to 1 if a capture occurred.
   Implements single-step moves and single captures (multi-jumps not implemented).
*/
int apply_move(GameState* g, int from_sq, int to_sq, int* did_capture) {
    if (did_capture) *did_capture = 0;
    if (!square_is_valid(from_sq) || !square_is_valid(to_sq)) return 0;
    if (from_sq == to_sq) return 0;
    if (!belongs_to_player(g, g->turn, from_sq, NULL)) return 0;
    if (is_occupied(g, to_sq)) return 0;

    int from_r = from_sq / 8, from_c = from_sq % 8;
    int to_r   = to_sq   / 8, to_c   = to_sq   % 8;
    int dr = to_r - from_r;
    int dc = to_c - from_c;
    if (abs(dr) != abs(dc)) return 0; /* must be diagonal */

    int is_king = 0;
    belongs_to_player(g, g->turn, from_sq, &is_king);

    /* Directional constraints for non-kings */
    if (!is_king) {
        if (g->turn == 1 && dr != -1 && dr != -2) return 0; /* P1 moves up (toward row 0) */
        if (g->turn == 2 && dr != +1 && dr != +2) return 0; /* P2 moves down (toward row 7) */
    } else {
        if (!(abs(dr) == 1 || abs(dr) == 2)) return 0;
    }

    if (abs(dr) == 1) {
        /* simple move */
        uint64_t from_bb = (1ULL << from_sq);
        uint64_t to_bb   = (1ULL << to_sq);
        if (g->turn == 1) {
            if (g->p1 & from_bb) { g->p1 &= ~from_bb; g->p1 |= to_bb; }
            else { g->p1k &= ~from_bb; g->p1k |= to_bb; }
        } else {
            if (g->p2 & from_bb) { g->p2 &= ~from_bb; g->p2 |= to_bb; }
            else { g->p2k &= ~from_bb; g->p2k |= to_bb; }
        }
        do_promotions(g);
        g->turn = (g->turn == 1 ? 2 : 1);
        return 1;
    } else if (abs(dr) == 2) {
        /* capture */
        int mid_r = (from_r + to_r) / 2;
        int mid_c = (from_c + to_c) / 2;
        int mid_sq = mid_r * 8 + mid_c;
        if (!square_is_valid(mid_sq)) return 0;
        uint64_t mid_bb = (1ULL << mid_sq);

        int opp = (g->turn == 1 ? 2 : 1);
        int mid_is_king = 0;
        if (!belongs_to_player(g, opp, mid_sq, &mid_is_king)) return 0;

        uint64_t from_bb = (1ULL << from_sq);
        uint64_t to_bb   = (1ULL << to_sq);

        if (g->turn == 1) {
            if (g->p1 & from_bb) { g->p1 &= ~from_bb; g->p1 |= to_bb; }
            else { g->p1k &= ~from_bb; g->p1k |= to_bb; }
            if (mid_is_king) g->p2k &= ~mid_bb; else g->p2 &= ~mid_bb;
        } else {
            if (g->p2 & from_bb) { g->p2 &= ~from_bb; g->p2 |= to_bb; }
            else { g->p2k &= ~from_bb; g->p2k |= to_bb; }
            if (mid_is_king) g->p1k &= ~mid_bb; else g->p1 &= ~mid_bb;
        }
        if (did_capture) *did_capture = 1;
        do_promotions(g);
        g->turn = (g->turn == 1 ? 2 : 1);
        return 1;
    }
    return 0;
}

int current_player_has_moves(const GameState* g) {
    /* Simple check for any step or capture available */
    const int player = g->turn;
    for (int sq = 0; sq < 64; ++sq) {
        if (!square_is_valid(sq)) continue;
        int is_king = 0;
        if (!belongs_to_player(g, player, sq, &is_king)) continue;
        int r = sq / 8, c = sq % 8;
        int dirs[4][2] = { {-1,-1}, {-1,1}, {+1,-1}, {+1,+1} };
        for (int k = 0; k < 4; ++k) {
            int dr = dirs[k][0], dc = dirs[k][1];
            if (!is_king) {
                if (player == 1 && dr != -1) continue;
                if (player == 2 && dr != +1) continue;
            }
            int to = (r+dr) * 8 + (c+dc);
            if (square_is_valid(to) && !is_occupied(g, to)) return 1;
            /* capture check */
            int cap = (r+2*dr) * 8 + (c+2*dc);
            int mid = (r+dr) * 8 + (c+dc);
            if (square_is_valid(cap) && !is_occupied(g, cap)) {
                int mid_is_king = 0;
                if (square_is_valid(mid)) {
                    if (belongs_to_player(g, (player==1?2:1), mid, &mid_is_king)) return 1;
                }
            }
        }
    }
    return 0;
}

int save_game(const GameState* g, const char* path) {
    FILE* f = fopen(path, "w");
    if (!f) return 0;
    fprintf(f, "%llu\n%llu\n%llu\n%llu\n%d\n",
            (unsigned long long)g->p1,
            (unsigned long long)g->p1k,
            (unsigned long long)g->p2,
            (unsigned long long)g->p2k,
            g->turn);
    fclose(f);
    return 1;
}

int load_game(GameState* g, const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) return 0;
    unsigned long long p1,p1k,p2,p2k; int t;
    if (fscanf(f, "%llu%llu%llu%llu%d", &p1,&p1k,&p2,&p2k,&t) != 5) { fclose(f); return 0; }
    g->p1 = (uint64_t)p1;
    g->p1k = (uint64_t)p1k;
    g->p2 = (uint64_t)p2;
    g->p2k = (uint64_t)p2k;
    g->turn = t;
    fclose(f);
    return 1;
}
