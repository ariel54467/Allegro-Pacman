// TODO-HACKATHON 3-9: Create scene_settings.h and scene_settings.c.
// No need to do anything for this part. We've already done it for
// you, so this 2 files is like the default scene template.
#include "scene_settings.h"
#include "scene_menu_object.h"
#include "scene_settings.h"
#include "scene_game.h"
#include "scene_menu.h"
#include "utility.h"
#include "shared.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_native_dialog.h>
#include <math.h>

float music_volume = 0.5;
float effect_volume = 0.5;

// Variables and functions with 'static' prefix at the top level of a
// source file is only accessible in that file ("file scope", also
// known as "internal linkage"). If other files has the same variable
// name, they'll be different variables.

/* Define your static vars / function prototypes below. */

// TODO-IF: More variables and functions that will only be accessed
// inside this scene. They should all have the 'static' prefix.

static Button right;
static Button left;
static Button soundmusic;
static Button mutemusic;
static Button soundeffect;
static Button muteeffect;
static Button c_up;
static Button c_down;
static Button c_left;
static Button c_right;
static ALLEGRO_SAMPLE_ID setmus;
static ALLEGRO_SAMPLE_ID effmus;
static ALLEGRO_BITMAP* skin1 = NULL;
static ALLEGRO_BITMAP* skin2 = NULL;
static ALLEGRO_BITMAP* skin3 = NULL;
static float musslide = 0.5;   
static float effslide = 0.5;  
static bool musicMuted = false;
bool effectMuted = false;
bool keyup_c = false;
bool keydown_c = false;
bool keyleft_c = false;
bool keyright_c = false;
extern int pmans;

static void init() {
	right = button_create(220,525,50, 50, "Assets/right.png", "Assets/right1.png");
	left = button_create(65, 525, 50, 50, "Assets/left.png", "Assets/left1.png");
	soundmusic = button_create(90,200,50,50,"Assets/sound.png","Assets/sound1.png");
	mutemusic = button_create(90, 200, 50, 50, "Assets/mute.png", "Assets/mute1.png");
	soundeffect= button_create(90, 350, 50, 50, "Assets/sound.png", "Assets/sound1.png");
	muteeffect= button_create(90, 350, 50, 50, "Assets/mute.png", "Assets/mute1.png");
	c_up = button_create(425, 525, 60, 60, "Assets/keyup.png", "Assets/keyup1.png");
	c_down = button_create(500, 525, 60, 60, "Assets/down.png", "Assets/down1.png");
	c_left = button_create(575, 525, 60, 60, "Assets/keyleft.png", "Assets/keyleft1.png");
	c_right= button_create(650, 525, 60, 60, "Assets/rightbu.png", "Assets/rightbu1.png");
	stop_bgm(setmus);
	setmus = play_bgm(settingmus, music_volume);
	skin1 = load_bitmap("Assets/pacman_move.png");
	skin2 = load_bitmap("Assets/bebek.png");
	skin3 = load_bitmap("Assets/pokeball.png");

}
static void draw(void ){
	al_clear_to_color(al_map_rgb(0, 0, 0));
	al_draw_text(
		menuFont,
		al_map_rgb(255, 255, 255),
		SCREEN_W/2,
		SCREEN_H - 150,
		ALLEGRO_ALIGN_CENTER,
		"<ENTER> Back to menu & Save Setting"
	);
	
	al_draw_textf(menuFont, al_map_rgb(255, 255, 255),150, 160,
		ALLEGRO_ALIGN_LEFT,"BGM Volume: %.2f",music_volume);
	al_draw_filled_rectangle(150, 200, 700, 250, al_map_rgb(255, 255, 255));
	al_draw_filled_rectangle(150, 200, 150 + musslide * 550, 250, al_map_rgb(255, 0, 0));
	al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 150, 310,
		ALLEGRO_ALIGN_LEFT, "Effect Volume: %.2f", effect_volume);
	al_draw_filled_rectangle(150, 350,700, 400, al_map_rgb(255, 255, 255)); 
	al_draw_filled_rectangle(150,350,150+ effslide * 550,400, al_map_rgb(255, 0, 0));
	

	if (musicMuted) {
		drawButton(mutemusic);
	}
	if (effectMuted) {
		drawButton(muteeffect);
	}
	if (!musicMuted) {
		drawButton(soundmusic);
	}
	if (!effectMuted) {
		drawButton(soundeffect);
	}
	if (keyup_c || keydown_c || keyright_c || keyleft_c) {
		al_draw_text(menuFont, al_map_rgb(255, 255, 255), 565, 600,
			ALLEGRO_ALIGN_CENTER, "ENTER KEY BIND");
	}
	/*
	if (!keyup_c &&!keydown_c && !keyright_c &&!keyleft_c) {
		if(changed_up>=1&&changed_up<=26)
		al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 600,
			ALLEGRO_ALIGN_LEFT, "Up:%c",changed_up+64);
		else if (changed_up >= 27 && changed_up <= 36) {
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:%c", changed_up + 21);
		}
		else if (changed_up >= 47 && changed_up <= 58) {
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:F%d", changed_up -46);
		}
		else if (changed_up == 59) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:Escape");
		}
		else if (changed_up == 60) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:Tilde(`)");
		}
		else if (changed_up == 61) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:'-'");
		}
		else if (changed_up == 62) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:'='");
		}
		else if (changed_up == 63) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:Backspace");
		}
		else if (changed_up == 64) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:TAB");
		}
		else if (changed_up == 65) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:'['");
		}
		else if (changed_up == 66) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:']'");
		}
		else if (changed_up == 68) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:';'");
		}
		else if (changed_up == 69) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up: '");
		}
		else if (changed_up == 70) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:'\\'");
		}
		else if (changed_up == 72) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:','");
		}
		else if (changed_up == 73) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:'.'");
		}
		else if (changed_up == 74) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:'/'");
		}
		else if (changed_up == 75) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:SPACE");
		}
		else if (changed_up == 77) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:Delete");
		}
		else if (changed_up == 82) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:Arrow Left");
		}
		else if (changed_up == 83) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:Arrow Right");
		}
		else if (changed_up == 84) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:Arrow Up");
		}
		else if (changed_up == 85) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:Arrow Down");
		}
		else if (changed_up == 82) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:Arrow Left");
		}
		else if (changed_up ==215) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:L-Shift");
		}
		else if (changed_up == 216) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:R-Shift");
		}
		else if (changed_up == 217) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:L-Ctrl");
		}
		else if (changed_up == 218) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:R-Ctrl");
		}
		else if (changed_up == 219) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:L-ALT");
		}
		else if (changed_up == 220) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 600,
				ALLEGRO_ALIGN_LEFT, "Up:R-ALT");
		}
		if (changed_down >= 1 && changed_down <= 26)
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:%c", changed_down + 64);
		else if (changed_down >= 27 && changed_down <= 36) {
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:%c", changed_down + 21);
		}
		else if (changed_down >= 47 && changed_down <= 58) {
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:F%d", changed_down - 46);
		}
		else if (changed_down == 59) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:Escape");
		}
		else if (changed_down == 60) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:Tilde(`)");
		}
		else if (changed_down == 61) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:'-'");
		}
		else if (changed_down == 62) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:'='");
		}
		else if (changed_down == 63) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:Backspace");
		}
		else if (changed_down == 64) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:TAB");
		}
		else if (changed_down == 65) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:'['");
		}
		else if (changed_down == 66) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:']'");
		}
		else if (changed_down == 68) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:';'");
		}
		else if (changed_down == 69) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down: '");
		}
		else if (changed_down == 70) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:'\\'");
		}
		else if (changed_down == 72) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:','");
		}
		else if (changed_down == 73) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:'.'");
		}
		else if (changed_down == 74) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:'/'");
		}
		else if (changed_down == 75) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:SPACE");
		}
		else if (changed_down == 77) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:Delete");
		}
		else if (changed_down == 82) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:Arrow Left");
		}
		else if (changed_down == 83) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:Arrow Right");
		}
		else if (changed_down == 84) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:Arrow Down");
		}
		else if (changed_down == 85) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:Arrow Down");
		}
		else if (changed_down == 82) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:Arrow Left");
		}
		else if (changed_down == 215) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:L-Shift");
		}
		else if (changed_down == 216) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:R-Shift");
		}
		else if (changed_down == 217) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:L-Ctrl");
		}
		else if (changed_down == 218) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:R-Ctrl");
		}
		else if (changed_down == 219) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:L-ALT");
		}
		else if (changed_down == 220) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 650,
				ALLEGRO_ALIGN_LEFT, "Down:R-ALT");
		}
		if (changed_right >= 1 && changed_right <= 26)
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:%c", changed_right + 64);
		else if (changed_right >= 27 && changed_right <= 36) {
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:%c", changed_right + 21);
		}
		else if (changed_right >= 47 && changed_right <= 58) {
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:F%d", changed_right - 46);
		}
		else if (changed_right == 59) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:Escape");
		}
		else if (changed_right == 60) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:Tilde(`)");
		}
		else if (changed_right == 61) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:'-'");
		}
		else if (changed_right == 62) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:'='");
		}
		else if (changed_right == 63) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:Backspace");
		}
		else if (changed_right == 64) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:TAB");
		}
		else if (changed_right == 65) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:'['");
		}
		else if (changed_right == 66) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:']'");
		}
		else if (changed_right == 68) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:';'");
		}
		else if (changed_right == 69) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right: '");
		}
		else if (changed_right == 70) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:'\\'");
		}
		else if (changed_right == 72) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:','");
		}
		else if (changed_right == 73) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:'.'");
		}
		else if (changed_right == 74) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:'/'");
		}
		else if (changed_right == 75) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:SPACE");
		}
		else if (changed_right == 77) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:Delete");
		}
		else if (changed_right == 82) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:Arrow Left");
		}
		else if (changed_right == 83) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:Arrow Right");
		}
		else if (changed_right == 84) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:Arrow Right");
		}
		else if (changed_right == 85) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:Arrow Right");
		}
		else if (changed_right == 82) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:Arrow Left");
		}
		else if (changed_right == 215) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:L-Shift");
		}
		else if (changed_right == 216) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:R-Shift");
		}
		else if (changed_right == 217) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:L-Ctrl");
		}
		else if (changed_right == 218) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:R-Ctrl");
		}
		else if (changed_right == 219) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:L-ALT");
		}
		else if (changed_right == 220) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 700,
				ALLEGRO_ALIGN_LEFT, "Right:R-ALT");
		}
		if (changed_left >= 1 && changed_left <= 26)
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:%c", changed_left + 64);
		else if (changed_left >= 27 && changed_left <= 36) {
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:%c", changed_left + 21);
		}
		else if (changed_left >= 47 && changed_left <= 58) {
			al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:F%d", changed_left - 46);
		}
		else if (changed_left == 59) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:Escape");
		}
		else if (changed_left == 60) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:Tilde(`)");
		}
		else if (changed_left == 61) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:'-'");
		}
		else if (changed_left == 62) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:'='");
		}
		else if (changed_left == 63) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:Backspace");
		}
		else if (changed_left == 64) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:TAB");
		}
		else if (changed_left == 65) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:'['");
		}
		else if (changed_left == 66) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:']'");
		}
		else if (changed_left == 68) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:';'");
		}
		else if (changed_left == 69) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left: '");
		}
		else if (changed_left == 70) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:'\\'");
		}
		else if (changed_left == 72) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:','");
		}
		else if (changed_left == 73) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:'.'");
		}
		else if (changed_left == 74) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:'/'");
		}
		else if (changed_left == 75) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:SPACE");
		}
		else if (changed_left == 77) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:Delete");
		}
		else if (changed_left == 82) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:Arrow Left");
		}
		else if (changed_left == 83) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:Arrow Left");
		}
		else if (changed_left == 84) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:Arrow Left");
		}
		else if (changed_left == 85) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:Arrow Left");
		}
		else if (changed_left == 82) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:Arrow Left");
		}
		else if (changed_left == 215) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:L-Shift");
		}
		else if (changed_left == 216) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:R-Shift");
		}
		else if (changed_left == 217) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:L-Ctrl");
		}
		else if (changed_left == 218) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:R-Ctrl");
		}
		else if (changed_left == 219) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:L-ALT");
		}
		else if (changed_left == 220) {
			al_draw_text(menuFont, al_map_rgb(255, 255, 255), 425, 750,
				ALLEGRO_ALIGN_LEFT, "Left:R-ALT");
		}

	}
	*/
	if (pmans == 1) {
		al_draw_scaled_bitmap(skin1, 0, 0, 16, 16, 140, 525, 60, 60, 0);
		al_draw_text(
			menuFont,
			al_map_rgb(255, 255, 255),
			180,590,
			ALLEGRO_ALIGN_CENTER,
			"Default skin");
	}
	else if (pmans == 2) {
		al_draw_scaled_bitmap(skin2, 0, 0, 16, 16, 140, 525, 60, 60, 0);
		al_draw_text(
			menuFont,
			al_map_rgb(255, 255, 255),
			180, 590,
			ALLEGRO_ALIGN_CENTER,
			"Quack Quack");
	}
	else if (pmans == 3) {
		al_draw_scaled_bitmap(skin3, 0, 0, 16, 16, 140, 525, 60, 60, 0);
		al_draw_text(
			menuFont,
			al_map_rgb(255, 255, 255),
			180, 590,
			ALLEGRO_ALIGN_CENTER,
			"Pokeball");
	}
	drawButton(right);
	drawButton(left);
	drawButton(c_up);
	drawButton(c_down);
	drawButton(c_left);
	drawButton(c_right);
}

static void on_key_down(int keycode) {
	if (keyup_c) {
		if (keycode != changed_down && keycode != changed_left && keycode != changed_right) {
			changed_up = keycode;
		}
		keyup_c = false;
	}
	if (keydown_c) {
		if (keycode != changed_up && keycode != changed_left && keycode != changed_right) {
			changed_down = keycode;
		}
		keydown_c = false;
	}
	if (keyleft_c) {
		if (keycode != changed_down && keycode != changed_up && keycode != changed_right) {
			changed_left = keycode;
		}
		keyleft_c = false;
	}
	if (keyright_c) {
		if (keycode != changed_down && keycode != changed_left && keycode != changed_right) {
			changed_right = keycode;
		}
		keyright_c = false;
	}
	switch (keycode) {
		case ALLEGRO_KEY_ENTER:
			stop_bgm(setmus);
			stop_bgm(effmus);
			game_change_scene(scene_menu_create());
			break;
		default:
			break;
	}
}


static bool musdrag = false;
static bool effdrag = false;

static void on_mouse_down(int button, int x, int y, int dz) {
	static float temp1;
	static float temp2;
	if (c_up.hovered && ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
		keyup_c =!keyup_c;
		keyleft_c = false;
		keydown_c = false;
		keyright_c = false;
	}
	if (c_down.hovered && ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
		keydown_c = !keydown_c;
		keyleft_c = false;
		keyup_c = false;
		keyright_c = false;
	}
	if (c_left.hovered && ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
		keyleft_c = !keyleft_c;
		keyup_c = false;
		keydown_c = false;
		keyright_c = false;
	}
	if (c_right.hovered && ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
		keyright_c = !keyright_c;
		keyleft_c = false;
		keydown_c = false;
		keyup_c = false;
	}
	if (right.hovered && ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
		if (pmans == 3) pmans = 1;
		else pmans += 1;
	}
	if (left.hovered && ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
		if (pmans == 1) pmans = 3;
		else pmans -= 1;
	}
	if (button == 1) {
		if (x >= 150 && x <= 700 && y >= 200 && y <= 250) {
			musdrag = true;
			musslide = (x- 150) / 550.0f;
			if (musslide <= 0.0f) {
				musslide = 0.0f;
				musicMuted = true;
			}
			if (musslide > 0.0f) {
				musicMuted = false;
			}
			if (musslide > 1.0f) musslide = 1.0f;
			music_volume = musslide;
			stop_bgm(setmus);
			stop_bgm(effmus);
			setmus = play_bgm(settingmus, music_volume);
		}
		else if (soundmusic.hovered&&ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
			musicMuted = !musicMuted;
			if (musicMuted) {
				temp1 = musslide;
				music_volume = 0;
				musslide = 0;
				stop_bgm(setmus);
			}
			else {
				music_volume = temp1;
				musslide = temp1;
				setmus = play_bgm(settingmus, music_volume);
			}
		}
		else if (x >= 150 && x <= 700 && y >= 350 && y <= 400) {
			effdrag = true;
			effslide = (x - 150) / 550.0f;
			if (effslide <= 0.0f) {
				effslide = 0.0f;
				effectMuted = true;
			}
			if (effslide > 0.0f) {
				effectMuted = false;
			}
			if (effslide > 1.0f) effslide = 1.0f;
			effect_volume = effslide;
			stop_bgm(effmus);
			stop_bgm(setmus);
			effmus = play_audio(PACMAN_MOVESOUND, effect_volume);
		}
		else if (soundeffect.hovered&&ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
			effectMuted = !effectMuted; 
			if (effectMuted) {
				temp2 = effslide;
				effect_volume = 0;
				effslide = 0;
			}
			else {
				effect_volume = temp2;
				effslide = temp2;
			}
			stop_bgm(effmus);
			effmus = play_bgm(PACMAN_MOVESOUND, effect_volume);
		}
		
	}
}

static void on_mouse_up(int button, int x, int y, int dz) {
	if (ALLEGRO_EVENT_MOUSE_BUTTON_UP) {
		musdrag = false;
		effdrag = false;
	}
}

static void on_mouse_move(int x, int y, int dx, int dy) {
	
	right.hovered = buttonHover(right, y, dx);
	left.hovered = buttonHover(left, y, dx);
	soundmusic.hovered = buttonHover(soundmusic, y, dx);
	mutemusic.hovered = buttonHover(mutemusic, y, dx);
	soundeffect.hovered = buttonHover(soundeffect, y, dx);
	muteeffect.hovered = buttonHover(muteeffect, y, dx);
	c_up.hovered = buttonHover(c_up, y, dx);
	c_down.hovered = buttonHover(c_down, y, dx);
	c_left.hovered = buttonHover(c_left, y, dx);
	c_right.hovered = buttonHover(c_right, y, dx);
	if (musdrag) {
		if (y >= 150 && y <= 700 && dx >= 200 && dx <= 250) {
			musslide = (y - 150) / 550.0f;
			if (musslide <= 0.0f) {
				musslide = 0.0f;
				musicMuted = true;
			}
			if (musslide > 0.0f) {
				musicMuted = false;
			}
			if (musslide > 1.0f) musslide = 1.0f;
			music_volume = musslide;
			
			stop_bgm(setmus);
			stop_bgm(effmus);
			setmus = play_bgm(settingmus, music_volume);
			
		}
	}
	else if (effdrag) {
	 if (y >= 150 && y <= 700 && dx >= 350 && dx <= 400) {
		effslide = (y - 150) / 550.0f;
		if (effslide <= 0.0f) {
			effslide = 0.0f;
			effectMuted = true;
		}if (effslide > 0.0f) {
			effectMuted = false;
		}
		if (effslide > 1.0f) effslide = 1.0f;
		effect_volume = effslide;
		stop_bgm(effmus);
		stop_bgm(setmus);
		effmus = play_audio(PACMAN_MOVESOUND, effect_volume);
		}
	}
}

void destroy() {
	al_destroy_bitmap(skin1);
	al_destroy_bitmap(skin2);
	al_destroy_bitmap(skin3);
	al_destroy_bitmap(right.default_img);
	al_destroy_bitmap(right.hovered_img);
	al_destroy_bitmap(left.default_img);
	al_destroy_bitmap(left.hovered_img);
	al_destroy_bitmap(soundmusic.default_img);
	al_destroy_bitmap(mutemusic.hovered_img);
	al_destroy_bitmap(soundeffect.default_img);
	al_destroy_bitmap(muteeffect.hovered_img);
	al_destroy_bitmap(c_up.hovered_img);
	al_destroy_bitmap(c_up.default_img);
	al_destroy_bitmap(c_down.hovered_img);
	al_destroy_bitmap(c_down.default_img);
	al_destroy_bitmap(c_left.hovered_img);
	al_destroy_bitmap(c_left.default_img);
	al_destroy_bitmap(c_right.hovered_img);
	al_destroy_bitmap(c_right.default_img);
}


Scene scene_settings_create(void) {
	Scene scene;
	memset(&scene, 0, sizeof(Scene));
	scene.initialize = &init;
	scene.name = "Settings";
	scene.draw = &draw;
	scene.on_key_down = &on_key_down;
	scene.on_mouse_up = &on_mouse_up;
	scene.on_mouse_down = &on_mouse_down;
	scene.on_mouse_move = &on_mouse_move;
	// TODO-IF: Register more event callback functions such as keyboard, mouse, ...
	game_log("Settings scene created");
	return scene;
}

// TODO-Graphical_Widget:
// Just suggestions, you can create your own usage.
	// Selecting BGM:
	// 1. Declare global variables for storing the BGM. (see `shared.h`, `shared.c`)
	// 2. Load the BGM in `shared.c`.
	// 3. Create dropdown menu for selecting BGM in setting scene, involving `scene_settings.c` and `scene_setting.h.
	// 4. Switch and play the BGM if the corresponding option is selected.

	// Adjusting Volume:
	// 1. Declare global variables for storing the volume. (see `shared.h`, `shared.c`)
	// 2. Create a slider for adjusting volume in setting scene, involving `scene_settings.c` and `scene_setting.h.
		// 2.1. You may use checkbox to switch between mute and unmute.
	// 3. Adjust the volume and play when the button is pressed.

	// Selecting Map:
	// 1. Preload the map to `shared.c`.
	// 2. Create buttons(or dropdown menu) for selecting map in setting scene, involving `scene_settings.c` and `scene_setting.h.
		// 2.1. For player experience, you may also create another scene between menu scene and game scene for selecting map.
	// 3. Create buttons(or dropdown menu) for selecting map in setting scene, involving `scene_settings.c` and `scene_setting.h.
	// 4. Switch and draw the map if the corresponding option is selected.
		// 4.1. Suggestions: You may use `al_draw_bitmap` to draw the map for previewing. 
							// But the map is too large to be drawn in original size. 
							// You might want to modify the function to allow scaling.