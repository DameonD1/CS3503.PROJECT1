#ifndef CHECKERS_H
#define CHECKERS_H
#include <stdint.h>

/* Board is 8x8, squares numbered 0..63, row-major with 0 at top-left.
   Dark squares are those where (row+col) % 2 == 1.
   We'll use 64-bit bitboards and masks restricted to dark squares.
*/
typedef struct {
    uint64_t p1;   // Player 1 regular pieces (Red): move "up" (toward row 0)
    uint64_t p1k;  // Player 1 kings
    uint64_t p2;   // Player 2 regular pieces (Black): move "down" (toward row 7)
    uint64_t p2k;  // Player 2 kings
    int turn;      // 1 for Player 1 (Red), 2 for Player 2 (Black)
} GameState;

/* Masks */
extern const uint64_t VALID_SQUARES;   // all playable dark squares
extern const uint64_t FILE_A;          // left edge (col=0)
extern const uint64_t FILE_H;          // right edge (col=7)
extern const uint64_t RANK_0;          // top row (row=0)
extern const uint64_t RANK_7;          // bottom row (row=7)

/* Init, IO */
void init_start(GameState* g);
void print_board(const GameState* g);
int save_game(const GameState* g, const char* path);
int load_game(GameState* g, const char* path);

/* Gameplay */
int is_occupied(const GameState* g, int sq);
int current_player_has_moves(const GameState* g);
int apply_move(GameState* g, int from_sq, int to_sq, int* did_capture);

/* Helpers */
int square_is_valid(int sq);
int coords_to_sq(int r, int c);
void sq_to_coords(int sq, int* r, int* c);

#endif /* CHECKERS_H */
