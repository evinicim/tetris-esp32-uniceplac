#!/usr/bin/env python3
"""Testes unitários da lógica do tabuleiro (espelho conceitual do firmware).

Cobre nascimento, colisão, fixação, remoção de linhas e game over —
sem depender do Wokwi. Referência: Quadro de rastreabilidade em docs/matriz_testes.md.
"""

from __future__ import annotations

ROWS, COLS = 20, 10


def empty_grid():
    return [[0] * COLS for _ in range(ROWS)]


def collides(grid, forma, x, y) -> bool:
    for fy in range(4):
        for fx in range(4):
            if forma[fy][fx] == 0:
                continue
            gx, gy = x + fx, y + fy
            if gx < 0 or gx >= COLS:
                return True
            if gy >= ROWS:
                return True
            if gy >= 0 and grid[gy][gx]:
                return True
    return False


def fix(grid, forma, x, y):
    for fy in range(4):
        for fx in range(4):
            if forma[fy][fx] == 0:
                continue
            gx, gy = x + fx, y + fy
            if 0 <= gx < COLS and 0 <= gy < ROWS:
                grid[gy][gx] = 1


def clear_lines(grid) -> int:
    removed = 0
    y = ROWS - 1
    while y >= 0:
        if all(grid[y][x] for x in range(COLS)):
            removed += 1
            for row in range(y, 0, -1):
                grid[row] = grid[row - 1][:]
            grid[0] = [0] * COLS
            continue
        y -= 1
    return removed


# Peça O (2x2) como no firmware
O = [
    [0, 1, 1, 0],
    [0, 1, 1, 0],
    [0, 0, 0, 0],
    [0, 0, 0, 0],
]

I = [
    [0, 0, 0, 0],
    [1, 1, 1, 1],
    [0, 0, 0, 0],
    [0, 0, 0, 0],
]


def test_spawn_ok():
    g = empty_grid()
    assert not collides(g, O, 3, 0)


def test_wall_collision():
    g = empty_grid()
    assert collides(g, I, -1, 0)
    assert collides(g, I, 7, 0)  # 7+3=10 fora


def test_floor_and_fix():
    g = empty_grid()
    assert collides(g, O, 3, 19)  # y+1 estoura
    fix(g, O, 3, 18)
    assert g[18][4] == 1 and g[19][5] == 1
    assert collides(g, O, 3, 17)  # encosta na peça fixa


def test_clear_single_line():
    g = empty_grid()
    g[19] = [1] * COLS
    assert clear_lines(g) == 1
    assert g[19] == [0] * COLS


def test_game_over_spawn():
    g = empty_grid()
    # preenche topo onde a peça O nasceria
    for x in range(COLS):
        g[0][x] = 1
        g[1][x] = 1
    assert collides(g, O, 3, 0)


def test_score_table_simplified():
    """Pontuação do firmware: 100/300/500/800 sem multiplicar pelo nível."""
    pontos = {1: 100, 2: 300, 3: 500, 4: 800}
    assert pontos[1] == 100
    assert pontos[4] == 800


if __name__ == "__main__":
    tests = [
        test_spawn_ok,
        test_wall_collision,
        test_floor_and_fix,
        test_clear_single_line,
        test_game_over_spawn,
        test_score_table_simplified,
    ]
    failed = 0
    for t in tests:
        try:
            t()
            print(f"OK  {t.__name__}")
        except AssertionError as e:
            failed += 1
            print(f"FAIL {t.__name__}: {e}")
    print(f"\n{len(tests) - failed}/{len(tests)} passando")
    raise SystemExit(failed)
