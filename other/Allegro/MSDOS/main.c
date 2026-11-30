#include <stdio.h>
#include "allegro.h"

/*
  "If you get C programmer with bad code habits... uuugggghhhhhhh
  U pretty much need to reverse-engineer it at that point"
  - Kinu
  
  (literally describes me <3)
*/

int upd_posX(int tmpx, int tmpw) {
  return tmpx + tmpw;
}

int upd_posY(int tmpy, int tmph) {
  return tmpy + tmph;
}

void bound_check(int *y1, int *y2, int h) {
    if (*y2 > SCREEN_H) *y1 = SCREEN_H - h;
    if (*y1 < 0) *y1 = 0;
}

void upd_lpdl(int *prev_up, int *prev_down, int *lc1y) {
      int cur_up = key[KEY_UP] ? 1 : 0;
      int up_clicked = (cur_up && !*prev_up);
      *prev_up = cur_up;
      
      int cur_down = key[KEY_DOWN] ? 1 : 0;
      int down_clicked = (cur_down && !*prev_down);
      *prev_down = cur_down;
      
      if (up_clicked) *lc1y -= 4;
      if (down_clicked) *lc1y += 4;
}

volatile int ticks = 0;

void ai(int *y, int h, int follow, int h1) {
	if ((*y + h/2) < (follow + h1/2)) { (*y)++; }
	else 				  { (*y)--; }
	/* Neat */
}

void ball(int *x, int *y, int *sx, int *sy, int w, int h) {
	*x += *sx;
	*y += *sy;

	if (*y < 0 || *y > SCREEN_H - h) *sy *= -1;
	if (*x < 0 || *x > SCREEN_W - w) { *x = SCREEN_W/2; *y = SCREEN_H/2; };
}

void tick_handler(void) {
    ticks++;
}
END_OF_FUNCTION(tick_handler)


int main(void) {
	BITMAP *buffer;
	int col_bg, col_fg;
	int lc1x, lc1y, lw, lh, lc2x, lc2y, rw, rh, rc1y, rc1x, rc2x, rc2y;
	int b1x, b1y, bw, bh, b2x, b2y, bsx, bsy;

	allegro_init();
	install_keyboard();
	install_timer();
	set_gfx_mode(GFX_AUTODETECT, 320, 200, 0, 0);
	
	LOCK_VARIABLE(ticks);
	LOCK_FUNCTION(tick_handler);
	
	install_int_ex(tick_handler, BPS_TO_TIMER(30));
	
	
	/*
	 * textout_centre_ex(screen, font, "Allegro 4 DOS", 
	 *		SCREEN_W/2, SCREEN_H/2, makecol(255,255,255), 0);
	*/

	buffer = create_bitmap(SCREEN_W, SCREEN_H);
	if (!buffer) {
		set_gfx_mode(GFX_TEXT, 0, 0, 0, 0);
		return 1;
	}

	col_bg = 0; // black
	col_fg = 12; // red :-)
	

	/* Init */
	lc1x = 5;
	lc1y = 5;
	lw = 3;
	lh = 15;
	lc2x = upd_posX(lc1x, lw);
	lc2y = upd_posY(lc1y, lh);

	rw = 3;
	rh = 15;
	rc1y = 5;
	rc1x = SCREEN_W - rw - 5;
	rc2x = upd_posX(rc1x, rw);
	rc2y = upd_posY(rc1y, rh);

	b1x = SCREEN_W/2;
	bw = 5; bh = 5;
	b1y = SCREEN_H/2;
	b2x = upd_posX(b1x, bw);
	b2y = upd_posY(b1y, bh);
	bsx = 1;
	bsy = 1;

	int prev_up = 0;
	int prev_down = 0;
	
	while (!key[KEY_ESC]) {
	        int drew = 0;
	        while (ticks > 0) {
	        ticks--;
	        /* Input */
		/* Im so fucking stupid cuz input is baked into
		    left paddle's update function lol
		    
		    Edit: FPS limiter made me consistent.
		*/
	        upd_lpdl(&prev_up, &prev_down, &lc1y);
		bound_check(&lc1y, &lc2y, lh);
		ai(&rc1y, rh, b1y, bh);
		ball(&b1x, &b1y, &bsx, &bsy, bw, bh);
		drew = 1;
		}
	        
	        if (drew) {
		clear_to_color(buffer, col_bg);
		/* Updates */
		lc2x = upd_posX(lc1x, lw); rc2x = upd_posX(rc1x, rw);
		lc2y = upd_posY(lc1y, lh); rc2y = upd_posY(rc1y, rh);
		b2x = upd_posX(b1x, bw);
		b2y = upd_posY(b1y, bh);
		
		/* Drawing */
		/* Paddles */
		rectfill(buffer, lc1x, lc1y, lc2x, lc2y, col_fg);
		rectfill(buffer, rc1x, rc1y, rc2x, rc2y, col_fg);
                /* Ball    */
		rectfill(buffer, b1x, b1y, b2x, b2y, col_fg);

                /* Display */
		blit(buffer, screen, 0, 0, 0, 0, SCREEN_W, SCREEN_H);
		/*---------------*/
		} else {
		rest(0);
		}
	}
	remove_int(tick_handler);
	destroy_bitmap(buffer);
	return 0;
}
END_OF_MAIN()
