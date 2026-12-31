#!/usr/bin/env python3
import os

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "Alpha.chr")

T_WOOD = 0x01
T_BL, T_BR, T_BT, T_BB = 0x02, 0x03, 0x04, 0x05
T_CTL, T_CTR, T_CBL, T_CBR = 0x06, 0x07, 0x08, 0x09
T_BARL, T_BARR = 0x0A, 0x0B
T_POINT = 0x70
T_WHITE, T_BLACK = 0x60, 0x64
T_WHITE_NUM, T_BLACK_NUM = 0xA0, 0xC8

T_DICE_1_4 = 0x0C
T_DICE_5_6 = 0xF0
T_CURSOR = 0x5B
T_TARGET = 0x5F
T_MINI_W = 0x68
T_MINI_B = 0x69
T_SPR_DIGIT = 0x30

# Authentic classic NES arcade font (6x7 with serifs & crisp double-vertical stems)
FONT = {
    "0": ["011110","110011","110111","111011","110011","110011","011110"],
    "1": ["001100","011100","110100","001100","001100","001100","111111"],
    "2": ["011110","110011","000011","001110","011000","110011","111111"],
    "3": ["011110","110011","000011","001110","000011","110011","011110"],
    "4": ["000110","001110","011110","110110","111111","000110","001111"],
    "5": ["111111","110000","111110","000011","000011","110011","011110"],
    "6": ["001110","011000","110000","111110","110011","110011","011110"],
    "7": ["111111","110011","000110","001100","001100","001100","001100"],
    "8": ["011110","110011","110011","011110","110011","110011","011110"],
    "9": ["011110","110011","110011","011111","000011","000110","011100"],
    "A": ["001100","011110","110011","110011","111111","110011","110011"],
    "B": ["111110","011011","011011","011110","011011","011011","111110"],
    "C": ["011110","110011","110000","110000","110000","110011","011110"],
    "D": ["111100","011110","011011","011011","011011","011110","111100"],
    "E": ["111111","011001","011000","011110","011000","011001","111111"],
    "F": ["111111","011001","011000","011110","011000","011000","111100"],
    "G": ["011110","110011","110000","110111","110011","110011","011111"],
    "H": ["110011","110011","110011","111111","110011","110011","110011"],
    "I": ["011110","001100","001100","001100","001100","001100","011110"],
    "K": ["111011","011011","011110","011100","011110","011011","111011"],
    "L": ["111100","011000","011000","011000","011000","011001","111111"],
    "M": ["110011","111111","111111","110111","110011","110011","110011"],
    "N": ["110011","111011","111111","111111","110111","110011","110011"],
    "O": ["011110","110011","110011","110011","110011","110011","011110"],
    "P": ["111110","011011","011011","011110","011000","011000","111100"],
    "R": ["111110","011011","011011","011110","011110","011011","111011"],
    "S": ["011111","110011","110000","011110","000011","110011","111110"],
    "T": ["111111","101101","001100","001100","001100","001100","011110"],
    "U": ["110011","110011","110011","110011","110011","110011","011110"],
    "V": ["110011","110011","110011","110011","011110","011110","001100"],
    "W": ["110011","110011","110011","110111","111111","111111","110011"],
    "Y": ["110011","110011","011110","001100","001100","001100","011110"],
    ":": ["000000","001100","001100","000000","001100","001100","000000"],
    "-": ["000000","000000","000000","111111","000000","000000","000000"],
}

# Compact 4x7 digits used inside 2-digit checker labels so both digits sit centered with wide margins
SMALL_DIGITS = {
    "0": ["0110","1001","1001","1001","1001","1001","0110"],
    "1": ["0110","1110","0110","0110","0110","0110","1111"],
    "2": ["0110","1001","0001","0010","0100","1000","1111"],
    "3": ["1110","0001","0001","0110","0001","0001","1110"],
    "4": ["0010","0110","1010","1111","0010","0010","0111"],
    "5": ["1111","1000","1110","0001","0001","1001","0110"],
    "6": ["0110","1000","1000","1110","1001","1001","0110"],
    "7": ["1111","1001","0010","0100","0100","0100","0100"],
    "8": ["0110","1001","1001","0110","1001","1001","0110"],
    "9": ["0110","1001","1001","0111","0001","0001","0110"],
}

def new_tile(f=0):
    return [[f]*8 for _ in range(8)]

def rows_tile(rows):
    return [[int(c) for c in r] for r in rows]

def font_tile(ch, bg=2, fg=0):
    t = new_tile(bg)
    for y, r in enumerate(FONT[ch]):
        for x, b in enumerate(r):
            if b == "1":
                t[y][x+1] = fg
    return t

def point_tiles(d):
    px = [[2]*16 for _ in range(80)]
    for y in range(80):
        dist = y if d == "down" else 79 - y
        l = 1 + (dist * 6) // 79
        r = 15 - l
        for x in range(l, r+1):
            px[y][x] = 3
        px[y][l] = px[y][r] = 0
        if r - l >= 4:
            px[y][r-1] = 1
    for x in range(16):
        if px[0 if d == "down" else 79][x] != 2:
            px[0 if d == "down" else 79][x] = 0
    return [[[px[r*8+py][s*8+p] for p in range(8)] for py in range(8)] for r in range(10) for s in range(2)]

def checker_tiles(w, lbl=None):
    fill, tc = (3, 0) if w else (1, 3)
    px = [[2]*16 for _ in range(16)]
    for y in range(16):
        for x in range(16):
            d2 = (x-7.5)**2 + (y-7.5)**2
            if d2 <= 33.64:
                px[y][x] = fill
            elif d2 <= 51.84:
                px[y][x] = 0
            if not lbl and (x-5.0)**2 + (y-5.0)**2 <= 2.89 and d2 <= 30.0:
                px[y][x] = 3 if w else 2
    if lbl:
        if len(lbl) == 1:
            # Single digit (6..9): centered 5x7 glyph
            for r in range(7):
                for c in range(5):
                    if FONT[lbl[0]][r][c] == "1":
                        px[5+r][6+c] = tc
        else:
            # Two digits (10..15): centered 4x7 glyphs at x=3 and x=9 (3px margin on both sides!)
            for ox, ch in ((4, lbl[0]), (8, lbl[1])):
                for r in range(7):
                    for c in range(4):
                        if SMALL_DIGITS[ch][r][c] == "1":
                            px[5+r][ox+c] = tc
    return [[[px[r*8+py][c*8+p] for p in range(8)] for py in range(8)] for r in range(2) for c in range(2)]

def dice_tiles(v):
    px = [[0]*16 for _ in range(16)]
    for y in range(1, 15):
        for x in range(1, 15):
            if x in (1, 14) and y in (1, 14):
                continue
            px[y][x] = 1 if (x in (1, 14) or y in (1, 14)) else 3
    pm = {
        1: [(7, 7)],
        2: [(4, 4), (10, 10)],
        3: [(3, 3), (7, 7), (11, 11)],
        4: [(4, 4), (10, 4), (4, 10), (10, 10)],
        5: [(3, 3), (11, 3), (7, 7), (3, 11), (11, 11)],
        6: [(4, 4), (10, 4), (4, 7), (10, 7), (4, 10), (10, 10)],
    }
    for cx, cy in pm[v]:
        px[cy][cx] = px[cy][cx+1] = px[cy+1][cx] = px[cy+1][cx+1] = 1
    return [[[px[r*8+py][c*8+p] for p in range(8)] for py in range(8)] for r in range(2) for c in range(2)]

def cursor_tiles():
    px = [[0]*16 for _ in range(16)]
    for i in range(5):
        for rx, ry in ((0, 0), (15, 0), (0, 15), (15, 15)):
            sx, sy = (1 if rx == 0 else -1), (1 if ry == 0 else -1)
            px[ry][rx+sx*i] = px[ry+sy*i][rx] = 3
            if i > 0:
                px[ry+sy][rx+sx*i] = px[ry+sy*i][rx+sx] = 1
    return [[[px[r*8+py][c*8+p] for p in range(8)] for py in range(8)] for r in range(2) for c in range(2)]

def build():
    bg = [new_tile(0) for _ in range(256)]
    bg[T_WOOD] = new_tile(2)
    bg[T_BL], bg[T_BR] = rows_tile(["00111112"]*8), rows_tile(["21111100"]*8)
    bg[T_BT] = rows_tile(["00000000", "00000000"] + ["11111111"]*5 + ["22222222"])
    bg[T_BB] = rows_tile(["22222222"] + ["11111111"]*5 + ["00000000", "00000000"])
    bg[T_CTL] = rows_tile(["00000000", "00000000"] + ["00111111"]*5 + ["00111112"])
    bg[T_CTR] = rows_tile(["00000000", "00000000"] + ["11111100"]*5 + ["21111100"])
    bg[T_CBL] = rows_tile(["00111112"] + ["00111111"]*5 + ["00000000", "00000000"])
    bg[T_CBR] = rows_tile(["21111100"] + ["11111100"]*5 + ["00000000", "00000000"])
    bg[T_BARL], bg[T_BARR] = rows_tile(["20111111"]*8), rows_tile(["11111102"]*8)
    for i, t in enumerate(point_tiles("down")):
        bg[T_POINT+i] = t
    for i, t in enumerate(point_tiles("up")):
        bg[T_POINT+20+i] = t
    for i, t in enumerate(checker_tiles(True)):
        bg[T_WHITE+i] = t
    for i, t in enumerate(checker_tiles(False)):
        bg[T_BLACK+i] = t
    for idx, c in enumerate(range(6, 16)):
        for s, t in enumerate(checker_tiles(True, str(c))):
            bg[T_WHITE_NUM+idx*4+s] = t
        for s, t in enumerate(checker_tiles(False, str(c))):
            bg[T_BLACK_NUM+idx*4+s] = t

    bg[0x20] = new_tile(2)
    for ch in FONT:
        bg[ord(ch)] = font_tile(ch, 2, 0)

    for d in range(1, 5):
        for s, t in enumerate(dice_tiles(d)):
            bg[T_DICE_1_4+(d-1)*4+s] = t
    for d in range(5, 7):
        for s, t in enumerate(dice_tiles(d)):
            bg[T_DICE_5_6+(d-5)*4+s] = t

    for s, t in enumerate(cursor_tiles()):
        bg[T_CURSOR+s] = t
    bg[T_TARGET] = rows_tile(["00011000", "00133100", "01333310", "13333331", "13333331", "01333310", "00133100", "00011000"])
    bg[T_MINI_W] = rows_tile(["00111100", "01333310", "13333331", "13333331", "13333331", "13333331", "01333310", "00111100"])
    bg[T_MINI_B] = rows_tile(["00111100", "01111110", "11111111", "11111111", "11111111", "11111111", "01111110", "00111100"])

    spr = [bg[i] for i in range(256)]
    for d in range(10):
        spr[T_SPR_DIGIT+d] = font_tile(str(d), 0, 2)
    return bg, spr

def enc(t):
    p0 = [sum(((t[y][x]&1)<<(7-x)) for x in range(8)) for y in range(8)]
    p1 = [sum((((t[y][x]>>1)&1)<<(7-x)) for x in range(8)) for y in range(8)]
    return bytes(p0 + p1)

bg, spr = build()
with open(OUT, "wb") as f:
    f.write(b"".join(enc(t) for t in bg) + b"".join(enc(t) for t in spr))
print("OK:", OUT)
