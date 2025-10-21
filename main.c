#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "bitops.h"
#include "checkers.h"

static void usage(void) {
    printf("Commands:\n");
    printf("  board                       - show board\n");
    printf("  move <from> <to>            - move piece (a3 b4 or indices 0..63)\n");
    printf("  save <file>                 - save game\n");
    printf("  load <file>                 - load game\n");
    printf("  help                        - show this help\n");
    printf("  quit                        - exit\n");
}

static int parse_square(const char* s) {
    if (!s || !*s) return -1;
    if (isdigit((unsigned char)s[0])) {
        int v = atoi(s);
        return (v >= 0 && v < 64) ? v : -1;
    }
    if (strlen(s) < 2) return -1;
    char file = tolower((unsigned char)s[0]);
    char rank = s[1];
    if (file < 'a' || file > 'h' || rank < '1' || rank > '8') return -1;
    int c = file - 'a';
    int r_from_bottom = (rank - '1');
    int r = 7 - r_from_bottom; /* internal row 0 is top */
    return r * 8 + c;
}

int main(void) {
    GameState g;
    init_start(&g);

    printf("Bitboard Checkers (C) — CS 3503 Project 1\n");
    print_board(&g);
    usage();

    char cmd[256];
    while (1) {
        printf("> ");
        if (!fgets(cmd, sizeof(cmd), stdin)) break;
        char* p = cmd;
        while (*p && isspace((unsigned char)*p)) ++p;
        if (!*p) continue;

        if (!strncmp(p, "board", 5)) {
            print_board(&g);
        } else if (!strncmp(p, "help", 4)) {
            usage();
        } else if (!strncmp(p, "quit", 4) || !strncmp(p, "exit", 4)) {
            break;
        } else if (!strncmp(p, "save", 4)) {
            char path[256];
            if (sscanf(p+4, "%255s", path) == 1) {
                if (save_game(&g, path)) printf("Saved to %s\n", path);
                else printf("Failed to save.\n");
            } else {
                printf("Usage: save <file>\n");
            }
        } else if (!strncmp(p, "load", 4)) {
            char path[256];
            if (sscanf(p+4, "%255s", path) == 1) {
                if (load_game(&g, path)) { printf("Loaded from %s\n", path); print_board(&g); }
                else printf("Failed to load.\n");
            } else {
                printf("Usage: load <file>\n");
            }
        } else if (!strncmp(p, "move", 4)) {
            char a[64], b[64];
            if (sscanf(p+4, "%63s %63s", a, b) == 2) {
                int from = parse_square(a);
                int to   = parse_square(b);
                if (from < 0 || to < 0) { printf("Bad square(s).\n"); continue; }
                int cap = 0;
                if (apply_move(&g, from, to, &cap)) {
                    printf("Move applied%s.\n", cap ? " (capture)" : "");
                    print_board(&g);
                    /* Win detection: if the next player has no pieces or no moves */
                    int next = g.turn;
                    uint64_t pbb = (next==1) ? (g.p1 | g.p1k) : (g.p2 | g.p2k);
                    if (pbb==0 || !current_player_has_moves(&g)) {
                        printf("Game over. Winner: %s\n", (next==1 ? "Player 2 (Black)" : "Player 1 (Red)"));
                        break;
                    }
                } else {
                    printf("Illegal move.\n");
                }
            } else {
                printf("Usage: move <from> <to>\n");
            }
        } else {
            printf("Unknown command. Type 'help'.\n");
        }
    }

    return 0;
}
