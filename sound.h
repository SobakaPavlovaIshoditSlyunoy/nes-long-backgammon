/* Тактильно-деревянный звуковой движок для NES (без пищащих синтезаторных нот) */

#define APU_PULSE1_CTRL (*(unsigned char*)0x4000)
#define APU_PULSE1_SWEEP (*(unsigned char*)0x4001)
#define APU_PULSE1_LO (*(unsigned char*)0x4002)
#define APU_PULSE1_HI (*(unsigned char*)0x4003)

#define APU_TRI_CTRL (*(unsigned char*)0x4008)
#define APU_TRI_LO (*(unsigned char*)0x400a)
#define APU_TRI_HI (*(unsigned char*)0x400b)

#define APU_NOISE_CTRL (*(unsigned char*)0x400c)
#define APU_NOISE_PERIOD (*(unsigned char*)0x400e)
#define APU_NOISE_LEN (*(unsigned char*)0x400f)

#define APU_STATUS (*(unsigned char*)0x4015)

#define SFX_NONE 0
#define SFX_TICK 1
#define SFX_SELECT 2
#define SFX_MOVE 3
#define SFX_ROLL 4
#define SFX_BEAROFF 5
#define SFX_WIN 6

unsigned char sfx_id = 0;
unsigned char sfx_timer = 0;

void sound_init(void) {
	APU_STATUS = 0x0f;
	APU_PULSE1_SWEEP = 0x08;
	APU_PULSE1_CTRL = 0x30;
	APU_TRI_CTRL = 0x00;
	APU_NOISE_CTRL = 0x30;
}

void play_sfx(unsigned char id) {
	sfx_id = id;
	sfx_timer = 0;
}

void sound_update(void) {
	if (sfx_id == SFX_NONE) return;

	if (sfx_id == SFX_TICK) {
		/* Сверхкороткий сухой щелчок (1 кадр = 16 мс, как прикосновение пальца к фишке) */
		if (sfx_timer == 0) {
			APU_NOISE_CTRL = 0x34;
			APU_NOISE_PERIOD = 0x03;
			APU_NOISE_LEN = 0x08;
		} else {
			APU_NOISE_CTRL = 0x30;
			sfx_id = SFX_NONE;
		}
	} else if (sfx_id == SFX_SELECT) {
		/* Лёгкий подъём фишки с доски (глухой деревянный призвук) */
		if (sfx_timer == 0) {
			APU_TRI_CTRL = 0x81;
			APU_TRI_LO = 0x55;
			APU_TRI_HI = 0x08;
			APU_NOISE_CTRL = 0x35;
			APU_NOISE_PERIOD = 0x04;
			APU_NOISE_LEN = 0x08;
		} else if (sfx_timer >= 2) {
			APU_TRI_CTRL = 0x00;
			APU_NOISE_CTRL = 0x30;
			sfx_id = SFX_NONE;
		}
	} else if (sfx_id == SFX_MOVE) {
		/* Сочный деревянный стук шашки о пустую доску (быстрый спад тона корпуса) */
		if (sfx_timer == 0) {
			APU_TRI_CTRL = 0x81;
			APU_TRI_LO = 0x48;
			APU_TRI_HI = 0x08;
			APU_NOISE_CTRL = 0x3a;
			APU_NOISE_PERIOD = 0x05;
			APU_NOISE_LEN = 0x08;
		} else if (sfx_timer == 1) {
			APU_TRI_LO = 0x88; /* Резкое падение резонанса — даёт эффект удара по дереву */
			APU_NOISE_CTRL = 0x34;
			APU_NOISE_PERIOD = 0x07;
		} else if (sfx_timer == 2) {
			APU_TRI_LO = 0xc0;
			APU_NOISE_CTRL = 0x31;
		} else {
			APU_TRI_CTRL = 0x00;
			APU_NOISE_CTRL = 0x30;
			sfx_id = SFX_NONE;
		}
	} else if (sfx_id == SFX_ROLL) {
		/* Неравномерный перекат двух костяных кубиков по дереву */
		if (sfx_timer == 0 || sfx_timer == 5 || sfx_timer == 9 || sfx_timer == 12 || sfx_timer == 14) {
			APU_NOISE_CTRL = (sfx_timer < 9) ? 0x39 : 0x35;
			APU_NOISE_PERIOD = 0x02 + (sfx_timer & 3);
			APU_NOISE_LEN = 0x08;
			APU_TRI_CTRL = 0x81;
			APU_TRI_LO = 0x42 + (sfx_timer << 2);
			APU_TRI_HI = 0x08;
		} else if (sfx_timer == 1 || sfx_timer == 6 || sfx_timer == 10 || sfx_timer == 13 || sfx_timer >= 15) {
			APU_NOISE_CTRL = 0x30;
			APU_TRI_CTRL = 0x00;
			if (sfx_timer >= 15) sfx_id = SFX_NONE;
		}
	} else if (sfx_id == SFX_BEAROFF) {
		/* Двойной глухой стук фишки в лоток за доской */
		if (sfx_timer == 0 || sfx_timer == 4) {
			APU_TRI_CTRL = 0x81;
			APU_TRI_LO = (sfx_timer == 0) ? 0x50 : 0x40;
			APU_TRI_HI = 0x08;
			APU_NOISE_CTRL = 0x38;
			APU_NOISE_PERIOD = 0x04;
			APU_NOISE_LEN = 0x08;
		} else if (sfx_timer == 2 || sfx_timer >= 6) {
			APU_TRI_CTRL = 0x00;
			APU_NOISE_CTRL = 0x30;
			if (sfx_timer >= 6) sfx_id = SFX_NONE;
		}
	} else if (sfx_id == SFX_WIN) {
		/* Торжественная барабанная дробь по деревянному корпусу доски */
		if (sfx_timer == 0 || sfx_timer == 5 || sfx_timer == 10 || sfx_timer == 18) {
			APU_TRI_CTRL = 0x81;
			APU_TRI_LO = (sfx_timer == 18) ? 0x38 : 0x58;
			APU_TRI_HI = 0x08;
			APU_NOISE_CTRL = 0x3b;
			APU_NOISE_PERIOD = 0x05;
			APU_NOISE_LEN = 0x08;
		} else if (sfx_timer == 2 || sfx_timer == 7 || sfx_timer == 12 || sfx_timer >= 24) {
			APU_TRI_CTRL = 0x00;
			APU_NOISE_CTRL = 0x30;
			if (sfx_timer >= 24) sfx_id = SFX_NONE;
		}
	}

	++sfx_timer;
}
