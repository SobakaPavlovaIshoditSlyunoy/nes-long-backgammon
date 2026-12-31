/* Длинные нарды для NES — отрисовка, управление и 8-битный звук */

#include "LIB/neslib.h"
#include "LIB/nesdoug.h"
#include "game.h"

const unsigned char palette[] = {
	0x0f, 0x17, 0x37, 0x30,
	0x0f, 0x17, 0x37, 0x16,
	0x0f, 0x17, 0x37, 0x30,
	0x0f, 0x0f, 0x37, 0x30,
	0x0f, 0x0f, 0x37, 0x30,
	0x0f, 0x0f, 0x37, 0x16,
	0x0f, 0x0f, 0x37, 0x28,
	0x0f, 0x0f, 0x37, 0x30
};

unsigned char pad_new;
unsigned char vram_buf[220];

unsigned char point_slot(unsigned char x) {
	if (x >= 2 && x <= 13) return (x - 2) >> 1;
	if (x >= 18 && x <= 29) return 6 + ((x - 18) >> 1);
	return 255;
}

unsigned char pal_at(unsigned char x, unsigned char y) {
	unsigned char slot, p, cnt, row, shown;

	if (state == ST_TITLE) {
		if (x >= 2 && x <= 3 && y >= 4 && y <= 25) return (((y - 4) >> 1) & 1) ? 0 : 3;
		if (x >= 28 && x <= 29 && y >= 4 && y <= 25) return (((y - 4) >> 1) & 1) ? 3 : 0;
		return 2;
	}
	if (state == ST_PAUSE || state == ST_GAME_OVER) return 2;

	if (y < 2 || y >= 28 || x < 2 || x >= 30) return 2;
	if ((x >= 14 && x <= 17) || (y >= 12 && y <= 17)) return 2;

	slot = point_slot(x);
	if (slot == 255) return 2;

	if (y <= 11) {
		p = slot;
		row = (y - 2) >> 1;
		cnt = pt_count[p];
		shown = (cnt > 5) ? 5 : cnt;
		if (cnt > 0 && row < shown) return (pt_owner[p] == SIDE_BLACK) ? 3 : 0;
		return (slot & 1) ? 0 : 1;
	}

	p = 12 + slot;
	row = (27 - y) >> 1;
	cnt = pt_count[p];
	shown = (cnt > 5) ? 5 : cnt;
	if (cnt > 0 && row < shown) return (pt_owner[p] == SIDE_BLACK) ? 3 : 0;
	return (slot & 1) ? 1 : 0;
}

unsigned char checker_tile(unsigned char owner, unsigned char count, unsigned char is_tip) {
	if (is_tip && count >= 6 && count <= 15) {
		return ((owner == SIDE_WHITE) ? T_WHITE_NUM : T_BLACK_NUM) + (count - 6) * 4;
	}
	return (owner == SIDE_WHITE) ? T_WHITE : T_BLACK;
}

unsigned char tile_at(unsigned char x, unsigned char y) {
	unsigned char side, slot, p, cnt, shown, row, sub, base;

	if (y == 0 && x == 0) return T_CTL;
	if (y == 0 && x == 31) return T_CTR;
	if (y == 29 && x == 0) return T_CBL;
	if (y == 29 && x == 31) return T_CBR;
	if (y == 0) return T_BT;
	if (y == 29) return T_BB;
	if (x == 0) return T_BL;
	if (x == 31) return T_BR;

	if (state == ST_TITLE) {
		if ((x == 2 || x == 3) && y >= 4 && y <= 25) {
			sub = ((y - 4) & 1) * 2 + (x - 2);
			return ((((y - 4) >> 1) & 1) ? T_WHITE : T_BLACK) + sub;
		}
		if ((x == 28 || x == 29) && y >= 4 && y <= 25) {
			sub = ((y - 4) & 1) * 2 + (x - 28);
			return ((((y - 4) >> 1) & 1) ? T_BLACK : T_WHITE) + sub;
		}
		return T_WOOD;
	}
	if (state == ST_PAUSE || state == ST_GAME_OVER) return T_WOOD;

	if (y >= 1 && y <= 28 && x == 15) return T_BARL;
	if (y >= 1 && y <= 28 && x == 16) return T_BARR;

	slot = point_slot(x);
	if (slot == 255) return T_WOOD;
	side = x & 1;

	if (y >= 2 && y <= 11) {
		p = slot;
		cnt = pt_count[p];
		shown = (cnt > 5) ? 5 : cnt;
		row = (y - 2) >> 1;
		if (cnt > 0 && row < shown) {
			sub = ((y - 2) & 1) * 2 + side;
			base = checker_tile(pt_owner[p], cnt, row == shown - 1);
			return base + sub;
		}
		return T_POINT + (y - 2) * 2 + side;
	}

	if (y >= 18 && y <= 27) {
		p = 12 + slot;
		cnt = pt_count[p];
		shown = (cnt > 5) ? 5 : cnt;
		row = (27 - y) >> 1;
		if (cnt > 0 && row < shown) {
			sub = ((y - 18) & 1) * 2 + side;
			base = checker_tile(pt_owner[p], cnt, row == shown - 1);
			return base + sub;
		}
		return T_POINT + 20 + (y - 18) * 2 + side;
	}

	return T_WOOD;
}
void draw_text(unsigned char x, unsigned char y, const char *str) {
	vram_adr(NTADR_A(x, y));
	while (*str) {
		vram_put((unsigned char)(*str));
		++str;
	}
}

void draw_bg_hud(void) {
	unsigned int wp = calc_pips(SIDE_WHITE);
	unsigned int bp = calc_pips(SIDE_BLACK);

	vram_adr(NTADR_A(2, 13));
	vram_put('W'); vram_put(':');
	vram_put('0' + (wp / 100));
	vram_put('0' + ((wp / 10) % 10));
	vram_put('0' + (wp % 10));
	vram_put(' ');
	vram_put('O'); vram_put('U'); vram_put('T'); vram_put(':');
	vram_put('0' + (white_off / 10));
	vram_put('0' + (white_off % 10));

	vram_adr(NTADR_A(2, 15));
	vram_put('B'); vram_put(':');
	vram_put('0' + (bp / 100));
	vram_put('0' + ((bp / 10) % 10));
	vram_put('0' + (bp % 10));
	vram_put(' ');
	vram_put('O'); vram_put('U'); vram_put('T'); vram_put(':');
	vram_put('0' + (black_off / 10));
	vram_put('0' + (black_off % 10));
}

void draw_board(void) {
	unsigned char x, y, ax, ay, attr;

	vram_inc(0);
	vram_adr(NAMETABLE_A);
	for (y = 0; y < 30; ++y) {
		for (x = 0; x < 32; ++x) {
			vram_put(tile_at(x, y));
		}
	}

	vram_adr(NAMETABLE_A + 0x3c0);
	for (ay = 0; ay < 8; ++ay) {
		for (ax = 0; ax < 8; ++ax) {
			attr = pal_at(ax * 4, ay * 4);
			attr |= pal_at(ax * 4 + 2, ay * 4) << 2;
			attr |= pal_at(ax * 4, ay * 4 + 2) << 4;
			attr |= pal_at(ax * 4 + 2, ay * 4 + 2) << 6;
			vram_put(attr);
		}
	}

	if (state == ST_TITLE) {
		draw_text(9, 6, "LONG BACKGAMMON");
		draw_text(10, 8, "RUSSIAN RULES");
		draw_text(10, 14, "1P VS CPU");
		draw_text(10, 17, "2 PLAYERS");
		draw_text(9, 23, "PRESS START OR A");
	} else if (state == ST_PAUSE) {
		draw_text(13, 7, "PAUSED");
		draw_text(12, 12, "RESUME");
		draw_text(12, 15, "RESTART");
		draw_text(12, 18, "MAIN MENU");
	} else if (state == ST_GAME_OVER) {
		draw_text(11, 11, (winner == SIDE_WHITE) ? "WHITE WINS:" : "BLACK WINS:");
		draw_text(8, 16, "PRESS START OR A");
	} else {
		draw_bg_hud();
	}

	board_dirty = 0;
	full_redraw = 0;
}

void update_point_vram(unsigned char p) {
	unsigned char bi = 0, xl, yt, row, ax, ay, attr;
	unsigned int addr, wp, bp;

	if (p < 24) {
		xl = pt_col[p];
		yt = (p < 12) ? 2 : 18;

		for (row = 0; row < 10; ++row) {
			addr = NTADR_A(xl, yt + row);
			vram_buf[bi++] = MSB(addr) | NT_UPD_HORZ;
			vram_buf[bi++] = LSB(addr);
			vram_buf[bi++] = 2;
			vram_buf[bi++] = tile_at(xl, yt + row);
			vram_buf[bi++] = tile_at(xl + 1, yt + row);
		}

		ax = xl >> 2;
		for (row = 0; row < 3; ++row) {
			ay = (yt >> 2) + row;
			addr = NAMETABLE_A + 0x3c0 + (ay << 3) + ax;
			attr = pal_at(ax * 4, ay * 4) | (pal_at(ax * 4 + 2, ay * 4) << 2) |
			       (pal_at(ax * 4, ay * 4 + 2) << 4) | (pal_at(ax * 4 + 2, ay * 4 + 2) << 6);
			vram_buf[bi++] = MSB(addr);
			vram_buf[bi++] = LSB(addr);
			vram_buf[bi++] = attr;
		}
	}

	wp = calc_pips(SIDE_WHITE);
	bp = calc_pips(SIDE_BLACK);

	addr = NTADR_A(4, 13);
	vram_buf[bi++] = MSB(addr) | NT_UPD_HORZ;
	vram_buf[bi++] = LSB(addr);
	vram_buf[bi++] = 10;
	vram_buf[bi++] = '0' + (wp / 100);
	vram_buf[bi++] = '0' + ((wp / 10) % 10);
	vram_buf[bi++] = '0' + (wp % 10);
	vram_buf[bi++] = ' ';
	vram_buf[bi++] = 'O'; vram_buf[bi++] = 'U'; vram_buf[bi++] = 'T'; vram_buf[bi++] = ':';
	vram_buf[bi++] = '0' + (white_off / 10);
	vram_buf[bi++] = '0' + (white_off % 10);

	addr = NTADR_A(4, 15);
	vram_buf[bi++] = MSB(addr) | NT_UPD_HORZ;
	vram_buf[bi++] = LSB(addr);
	vram_buf[bi++] = 10;
	vram_buf[bi++] = '0' + (bp / 100);
	vram_buf[bi++] = '0' + ((bp / 10) % 10);
	vram_buf[bi++] = '0' + (bp % 10);
	vram_buf[bi++] = ' ';
	vram_buf[bi++] = 'O'; vram_buf[bi++] = 'U'; vram_buf[bi++] = 'T'; vram_buf[bi++] = ':';
	vram_buf[bi++] = '0' + (black_off / 10);
	vram_buf[bi++] = '0' + (black_off % 10);

	vram_buf[bi] = NT_UPD_EOF;
	set_vram_update(vram_buf);
	ppu_wait_nmi();
	set_vram_update(NULL);
}

void point_cursor_xy(unsigned char p, unsigned char *sx, unsigned char *sy) {
	unsigned char cnt, shown;
	if (p == 24) {
		*sx = 15 * 8;
		*sy = (turn == SIDE_WHITE) ? (22 * 8) : (6 * 8);
		return;
	}
	*sx = pt_col[p] * 8;
	cnt = pt_count[p];
	shown = (cnt > 5) ? 5 : cnt;
	if (p < 12) *sy = (shown == 0) ? (2 * 8) : ((2 + (shown - 1) * 2) * 8);
	else *sy = (shown == 0) ? (26 * 8) : ((26 - (shown - 1) * 2) * 8);
}

void draw_2x2_spr(unsigned char x, unsigned char y, unsigned char tile, unsigned char attr) {
	oam_spr(x, y, tile, attr);
	oam_spr(x + 8, y, tile + 1, attr);
	oam_spr(x, y + 8, tile + 2, attr);
	oam_spr(x + 8, y + 8, tile + 3, attr);
}

void draw_sprites(void) {
	unsigned char sx, sy, p, d_attr, dx1, dx2;
	oam_clear();

	if (state == ST_TITLE) {
		oam_spr(8 * 8, vs_cpu ? (14 * 8) : (17 * 8), T_TARGET, 1);
		return;
	}
	if (state == ST_PAUSE) {
		oam_spr(10 * 8, (12 + pause_opt * 3) * 8, T_TARGET, 1);
		return;
	}
	if (state == ST_GAME_OVER) return;

	if (die1 > 0 && die2 > 0) {
		dx1 = (turn == SIDE_WHITE) ? (20 * 8) : (24 * 8);
		dx2 = dx1 + 24;
		d_attr = (turn == SIDE_WHITE) ? 0 : 1;
		draw_2x2_spr(dx1, 14 * 8, (die1 <= 4) ? (T_DICE_1_4 + (die1 - 1) * 4) : (T_DICE_5_6 + (die1 - 5) * 4), d_attr);
		draw_2x2_spr(dx2, 14 * 8, (die2 <= 4) ? (T_DICE_1_4 + (die2 - 1) * 4) : (T_DICE_5_6 + (die2 - 5) * 4), d_attr);
	}

	if (state == ST_NO_MOVES) {
		if ((frame_cnt & 8) == 0) {
			dx1 = (turn == SIDE_WHITE) ? (22 * 8 + 4) : (26 * 8 + 4);
			oam_spr(dx1, 12 * 8 + 4, T_TARGET, 1);
		}
		return;
	}

	if ((frame_cnt & 16) == 0 || state == ST_WAIT_ROLL || state == ST_CPU_THINK) {
		if (state == ST_WAIT_ROLL) {
			point_cursor_xy(head_point(turn), &sx, &sy);
			draw_2x2_spr(sx, sy, T_CURSOR, (turn == SIDE_WHITE) ? 0 : 1);
		} else {
			point_cursor_xy(cursor_idx, &sx, &sy);
			draw_2x2_spr(sx, sy, T_CURSOR, 2);
		}
	}

	if (state == ST_SELECT_DST) {
		for (p = 0; p < 25; ++p) {
			if (valid_dst[p]) {
				point_cursor_xy(p, &sx, &sy);
				oam_spr(sx + 4, sy + 4, T_TARGET, 1);
			}
		}
	}
}

void move_cursor_dir(signed char dir) {
	unsigned char start_step, s, cand, cur, step_i;
	if (state == ST_SELECT_SRC) {
		start_step = point_to_step(cursor_idx, turn);
		for (s = 1; s < 24; ++s) {
			cand = step_to_point((start_step + 24 + dir * s) % 24, turn);
			if (valid_src[cand]) { cursor_idx = cand; play_sfx(SFX_TICK); return; }
		}
	} else if (state == ST_SELECT_DST) {
		cur = cursor_idx;
		for (step_i = 1; step_i <= 25; ++step_i) {
			cand = (cur + 25 + dir * step_i) % 25;
			if (valid_dst[cand]) { cursor_idx = cand; play_sfx(SFX_TICK); return; }
		}
	}
}

void handle_input(void) {
	unsigned char i, p;
	pad_new = pad_trigger(0);

	if (state == ST_TITLE) {
		if (pad_new & (PAD_UP | PAD_DOWN | PAD_SELECT)) { vs_cpu = !vs_cpu; play_sfx(SFX_TICK); }
		if (pad_new & (PAD_A | PAD_START)) start_match();
		return;
	}

	if (state == ST_PAUSE) {
		if (pad_new & PAD_UP) { pause_opt = (pause_opt == 0) ? 2 : (pause_opt - 1); play_sfx(SFX_TICK); }
		else if (pad_new & PAD_DOWN) { pause_opt = (pause_opt == 2) ? 0 : (pause_opt + 1); play_sfx(SFX_TICK); }
		else if (pad_new & PAD_B) { play_sfx(SFX_TICK); state = prev_state; full_redraw = 1; board_dirty = 1; }
		else if (pad_new & (PAD_A | PAD_START)) {
			play_sfx(SFX_SELECT);
			if (pause_opt == 0) { state = prev_state; full_redraw = 1; board_dirty = 1; }
			else if (pause_opt == 1) start_match();
			else { state = ST_TITLE; full_redraw = 1; board_dirty = 1; }
		}
		return;
	}

	if (state == ST_GAME_OVER) {
		if (pad_new & (PAD_A | PAD_START)) { play_sfx(SFX_SELECT); state = ST_TITLE; full_redraw = 1; board_dirty = 1; }
		return;
	}

	if (pad_new & PAD_START) {
		play_sfx(SFX_SELECT);
		prev_state = state;
		pause_opt = 0;
		state = ST_PAUSE;
		full_redraw = 1;
		board_dirty = 1;
		return;
	}

	if (state == ST_NO_MOVES) {
		if (state_timer > 0) --state_timer;
		else end_turn();
		return;
	}

	if (state == ST_CPU_THINK) {
		if (state_timer > 0) --state_timer;
		else cpu_step();
		return;
	}

	if (state == ST_WAIT_ROLL) {
		if (pad_new & PAD_A) start_turn_roll();
		return;
	}

	if (pad_new & (PAD_LEFT | PAD_UP)) move_cursor_dir(-1);
	else if (pad_new & (PAD_RIGHT | PAD_DOWN)) move_cursor_dir(1);

	if (state == ST_SELECT_SRC) {
		if (pad_new & PAD_A) {
			if (valid_src[cursor_idx]) {
				play_sfx(SFX_SELECT);
				src_idx = cursor_idx;
				compute_valid_dests(src_idx);
				state = ST_SELECT_DST;
				for (i = 0; i < 24; ++i) {
					p = step_to_point(i, turn);
					if (valid_dst[p]) { cursor_idx = p; break; }
				}
				if (i == 24 && valid_dst[24]) cursor_idx = 24;
			}
		}
	} else if (state == ST_SELECT_DST) {
		if (pad_new & PAD_B) { play_sfx(SFX_TICK); state = ST_SELECT_SRC; cursor_idx = src_idx; }
		else if (pad_new & PAD_A) {
			if (valid_dst[cursor_idx]) execute_move(src_idx, cursor_idx);
		}
	}
}

void main(void) {
	ppu_off();
	oam_clear();
	pal_all(palette);
	sound_init();
	state = ST_TITLE;
	draw_board();
	scroll(0, 0);
	ppu_on_all();

	while (1) {
		ppu_wait_nmi();
		++frame_cnt;
		sound_update();
		handle_input();
		if (board_dirty) {
			if (!full_redraw && dirty_p1 != 255) {
				update_point_vram(dirty_p1);
				update_point_vram(dirty_p2);
				dirty_p1 = 255;
				dirty_p2 = 255;
			} else {
				pal_fade_to(4, 0);
				oam_clear();
				ppu_off();
				draw_board();
				ppu_on_all();
				draw_sprites();
				pal_fade_to(0, 4);
			}
			board_dirty = 0;
		}
		draw_sprites();
	}
}
