/* Длинные нарды для NES — игровая логика, правила, бот и звуковые триггеры */

#include "sound.h"

#define T_WOOD 0x01
#define T_BL 0x02
#define T_BR 0x03
#define T_BT 0x04
#define T_BB 0x05
#define T_CTL 0x06
#define T_CTR 0x07
#define T_CBL 0x08
#define T_CBR 0x09
#define T_BARL 0x0a
#define T_BARR 0x0b
#define T_POINT 0x70

#define T_WHITE 0x60
#define T_BLACK 0x64
#define T_WHITE_NUM 0xa0
#define T_BLACK_NUM 0xc8

#define T_DICE_1_4 0x0c
#define T_DICE_5_6 0xf0
#define T_CURSOR 0x5b
#define T_TARGET 0x5f
#define T_MINI_W 0x68
#define T_MINI_B 0x69
#define T_SPR_DIGIT 0x30

#define SIDE_WHITE 1
#define SIDE_BLACK 2

#define ST_TITLE 0
#define ST_WAIT_ROLL 1
#define ST_SELECT_SRC 2
#define ST_SELECT_DST 3
#define ST_CPU_THINK 4
#define ST_NO_MOVES 5
#define ST_GAME_OVER 6
#define ST_PAUSE 7

const unsigned char ccw_order[24] = {
	23, 22, 21, 20, 19, 18,
	17, 16, 15, 14, 13, 12,
	0,  1,  2,  3,  4,  5,
	6,  7,  8,  9,  10, 11
};

const unsigned char pt_col[24] = {
	2, 4, 6, 8, 10, 12,
	18, 20, 22, 24, 26, 28,
	2, 4, 6, 8, 10, 12,
	18, 20, 22, 24, 26, 28
};

unsigned char pt_owner[24];
unsigned char pt_count[24];

unsigned char turn;
unsigned char state = ST_TITLE;
unsigned char vs_cpu = 1;
unsigned char state_timer = 0;
unsigned char prev_state = ST_WAIT_ROLL;
unsigned char pause_opt = 0;
unsigned char winner = 0;

unsigned char turn_num;
unsigned char head_taken;
unsigned char white_off;
unsigned char black_off;

unsigned char die1, die2;
unsigned char moves_left[4];
unsigned char moves_count;

unsigned char cursor_idx;
unsigned char src_idx;
unsigned char valid_src[24];
unsigned char valid_dst[25];
unsigned char dst_die_mask[25];

unsigned char rng_seed1 = 0x5a;
unsigned char rng_seed2 = 0xa3;
unsigned char frame_cnt = 0;
unsigned char board_dirty = 0;
unsigned char full_redraw = 0;
unsigned char dirty_p1 = 255;
unsigned char dirty_p2 = 255;

unsigned char next_rand(void) {
	unsigned char t = rng_seed1 ^ (rng_seed1 << 3);
	rng_seed1 = rng_seed2;
	rng_seed2 = (rng_seed2 >> 1) ^ t ^ frame_cnt;
	return rng_seed2;
}

unsigned char roll_d6(void) {
	unsigned char r;
	do {
		r = next_rand() & 7;
	} while (r == 0 || r > 6);
	return r;
}

unsigned char point_to_step(unsigned char p, unsigned char side) {
	unsigned char i;
	for (i = 0; i < 24; ++i) {
		if (ccw_order[i] == p) {
			return (side == SIDE_WHITE) ? i : ((i + 12) % 24);
		}
	}
	return 0;
}

unsigned char step_to_point(unsigned char step, unsigned char side) {
	unsigned char idx = (side == SIDE_WHITE) ? step : ((step + 12) % 24);
	return ccw_order[idx];
}

unsigned char head_point(unsigned char side) {
	return (side == SIDE_WHITE) ? 23 : 0;
}

unsigned char all_in_home(unsigned char side) {
	unsigned char s, p;
	for (s = 0; s < 18; ++s) {
		p = step_to_point(s, side);
		if (pt_owner[p] == side && pt_count[p] > 0) return 0;
	}
	return 1;
}

unsigned int calc_pips(unsigned char side) {
	unsigned int total = 0;
	unsigned char p, step;
	for (p = 0; p < 24; ++p) {
		if (pt_owner[p] == side && pt_count[p] > 0) {
			step = point_to_step(p, side);
			total += (unsigned int)pt_count[p] * (unsigned int)(24 - step);
		}
	}
	return total;
}
unsigned char violates_prime(unsigned char side, unsigned char src_p, unsigned char dst_p) {
	unsigned char opp = (side == SIDE_WHITE) ? SIDE_BLACK : SIDE_WHITE;
	unsigned char consec = 0, max_consec = 0, block_end = 0, s, p, cnt;

	for (s = 0; s < 24; ++s) {
		p = ccw_order[s];
		cnt = (pt_owner[p] == side) ? pt_count[p] : 0;
		if (p == src_p && cnt > 0) --cnt;
		if (p == dst_p) ++cnt;

		if (cnt > 0) {
			++consec;
			if (consec >= 6) {
				max_consec = consec;
				block_end = s;
			}
		} else {
			consec = 0;
		}
	}
	if (max_consec < 6) return 0;

	for (s = 1; s <= 12; ++s) {
		p = ccw_order[(block_end + s) % 24];
		if (pt_owner[p] == opp && pt_count[p] > 0) return 0;
	}
	return 1;
}

unsigned char max_head_allowed(void) {
	if (turn_num <= 2 && die1 == die2) {
		if (die1 == 6 || die1 == 4 || die1 == 3) return 2;
	}
	return 1;
}

unsigned char can_single_step(unsigned char cur_p, unsigned char dist, unsigned char orig_src) {
	unsigned char step = point_to_step(cur_p, turn);
	unsigned char target_step = step + dist;
	unsigned char dst_p, s;

	if (cur_p == head_point(turn) && head_taken >= max_head_allowed()) return 255;

	if (target_step < 24) {
		dst_p = step_to_point(target_step, turn);
		if (pt_owner[dst_p] != 0 && pt_owner[dst_p] != turn) return 255;
		if (violates_prime(turn, orig_src, dst_p)) return 255;
		return dst_p;
	}

	if (!all_in_home(turn)) return 255;
	if (target_step == 24) return 24;

	for (s = 18; s < step; ++s) {
		dst_p = step_to_point(s, turn);
		if (pt_owner[dst_p] == turn && pt_count[dst_p] > 0) return 255;
	}
	return 24;
}

unsigned char count_bits(unsigned char m) {
	unsigned char c = 0;
	while (m) { c += (m & 1); m >>= 1; }
	return c;
}

void compute_valid_dests(unsigned char src_p) {
	unsigned char i, mask, m, cur_p, next_p, rem_mask, ok;
	unsigned char mask_pos[16];

	for (i = 0; i < 25; ++i) { valid_dst[i] = 0; dst_die_mask[i] = 0; }
	for (mask = 0; mask < 16; ++mask) mask_pos[mask] = 255;
	mask_pos[0] = src_p;

	for (mask = 1; mask < (1 << moves_count); ++mask) {
		ok = 1;
		for (m = 0; m < moves_count; ++m) {
			if ((mask & (1 << m)) && moves_left[m] == 0) { ok = 0; break; }
		}
		if (!ok) continue;

		for (m = 0; m < moves_count; ++m) {
			if (mask & (1 << m)) {
				rem_mask = mask ^ (1 << m);
				cur_p = mask_pos[rem_mask];
				if (cur_p != 255 && cur_p != 24) {
					next_p = can_single_step(cur_p, moves_left[m], src_p);
					if (next_p != 255) {
						mask_pos[mask] = next_p;
						valid_dst[next_p] = 1;
						if (dst_die_mask[next_p] == 0 || count_bits(mask) < count_bits(dst_die_mask[next_p])) {
							dst_die_mask[next_p] = mask;
						}
						break;
					}
				}
			}
		}
	}
}

void compute_valid_sources(void) {
	unsigned char p, m;
	for (p = 0; p < 24; ++p) {
		valid_src[p] = 0;
		if (pt_owner[p] == turn && pt_count[p] > 0) {
			for (m = 0; m < moves_count; ++m) {
				if (moves_left[m] > 0 && can_single_step(p, moves_left[m], p) != 255) {
					valid_src[p] = 1;
					break;
				}
			}
		}
	}
}

unsigned char any_valid_source(void) {
	unsigned char p;
	for (p = 0; p < 24; ++p) if (valid_src[p]) return 1;
	return 0;
}

unsigned char any_dice_left(void) {
	unsigned char m;
	for (m = 0; m < moves_count; ++m) if (moves_left[m] > 0) return 1;
	return 0;
}

void start_match(void) {
	unsigned char i, p;
	for (i = 0; i < 24; ++i) { pt_owner[i] = 0; pt_count[i] = 0; }
	pt_owner[0] = SIDE_BLACK; pt_count[0] = 15;
	pt_owner[23] = SIDE_WHITE; pt_count[23] = 15;

	turn_num = 1; head_taken = 0; white_off = 0; black_off = 0; winner = 0;
	dirty_p1 = 255; dirty_p2 = 255; full_redraw = 1; board_dirty = 1;

	do {
		die1 = roll_d6();
		die2 = roll_d6();
	} while (die1 == die2);

	play_sfx(SFX_ROLL);

	turn = (die1 > die2) ? SIDE_WHITE : SIDE_BLACK;
	moves_left[0] = die1; moves_left[1] = die2;
	moves_left[2] = 0; moves_left[3] = 0;
	moves_count = 2;

	compute_valid_sources();
	if (turn == SIDE_BLACK && vs_cpu) {
		state = ST_CPU_THINK;
		state_timer = 35;
	} else {
		state = ST_SELECT_SRC;
		for (i = 0; i < 24; ++i) {
			p = step_to_point(i, turn);
			if (valid_src[p]) { cursor_idx = p; break; }
		}
	}
}

void end_turn(void) {
	turn = (turn == SIDE_WHITE) ? SIDE_BLACK : SIDE_WHITE;
	++turn_num;
	moves_count = 0;
	if (turn == SIDE_BLACK && vs_cpu) { state = ST_CPU_THINK; state_timer = 24; }
	else state = ST_WAIT_ROLL;
}

void trigger_no_moves(void) {
	state = ST_NO_MOVES;
	state_timer = 70;
}

void start_turn_roll(void) {
	unsigned char i, p;
	die1 = roll_d6();
	die2 = roll_d6();
	play_sfx(SFX_ROLL);
	head_taken = 0;
	if (die1 == die2) {
		moves_left[0] = moves_left[1] = moves_left[2] = moves_left[3] = die1;
		moves_count = 4;
	} else {
		moves_left[0] = die1; moves_left[1] = die2;
		moves_left[2] = moves_left[3] = 0;
		moves_count = 2;
	}
	compute_valid_sources();
	if (!any_valid_source()) trigger_no_moves();
	else if (turn == SIDE_BLACK && vs_cpu) { state = ST_CPU_THINK; state_timer = 24; }
	else {
		state = ST_SELECT_SRC;
		for (i = 0; i < 24; ++i) {
			p = step_to_point(i, turn);
			if (valid_src[p]) { cursor_idx = p; break; }
		}
	}
}

void execute_move(unsigned char src_p, unsigned char dst_p) {
	unsigned char m, i, p;
	unsigned char mask = dst_die_mask[dst_p];

	for (m = 0; m < moves_count; ++m) if (mask & (1 << m)) moves_left[m] = 0;
	if (src_p == head_point(turn)) ++head_taken;

	--pt_count[src_p];
	if (pt_count[src_p] == 0) pt_owner[src_p] = 0;

	if (dst_p == 24) {
		if (turn == SIDE_WHITE) ++white_off;
		else ++black_off;
		if (white_off == 15 || black_off == 15) {
			play_sfx(SFX_WIN);
			winner = turn; state = ST_GAME_OVER; full_redraw = 1; board_dirty = 1;
			return;
		}
		play_sfx(SFX_BEAROFF);
	} else {
		pt_owner[dst_p] = turn;
		++pt_count[dst_p];
		play_sfx(SFX_MOVE);
	}

	dirty_p1 = src_p; dirty_p2 = dst_p; board_dirty = 1;

	compute_valid_sources();
	if (!any_valid_source()) {
		if (any_dice_left()) trigger_no_moves();
		else end_turn();
	} else if (turn == SIDE_BLACK && vs_cpu) { state = ST_CPU_THINK; state_timer = 20; }
	else {
		state = ST_SELECT_SRC;
		if (!valid_src[cursor_idx]) {
			for (i = 0; i < 24; ++i) {
				p = step_to_point(i, turn);
				if (valid_src[p]) { cursor_idx = p; break; }
			}
		}
	}
}

void cpu_step(void) {
	unsigned char p, d, step_src, step_dst, best_src = 255, best_dst = 255;
	int score, best_score = -10000;

	if (moves_count == 0) { start_turn_roll(); return; }
	compute_valid_sources();

	for (p = 0; p < 24; ++p) {
		if (!valid_src[p]) continue;
		compute_valid_dests(p);
		step_src = point_to_step(p, SIDE_BLACK);

		for (d = 0; d < 25; ++d) {
			if (!valid_dst[d]) continue;
			score = 0;
			if (d == 24) score += 200;
			else {
				step_dst = point_to_step(d, SIDE_BLACK);
				score += (step_dst - step_src) * 3;
				if (pt_count[d] == 1) score += 45;
				else if (pt_count[d] == 0) score += 18;
				else if (pt_count[d] >= 4) score -= 10;
				if (step_dst >= 18) score += 25;
			}
			if (pt_count[p] == 2) score -= 20;
			else if (pt_count[p] > 3) score += 10;
			score += (next_rand() & 3);

			if (score > best_score) { best_score = score; best_src = p; best_dst = d; }
		}
	}

	if (best_src != 255 && best_dst != 255) {
		compute_valid_dests(best_src);
		cursor_idx = best_dst;
		execute_move(best_src, best_dst);
	} else {
		trigger_no_moves();
	}
}
