// [shared.c]
// you should define the shared variable declared in the header here.

#include "shared.h"
#include "utility.h"
#include "game.h"
// #include "scene_menu.h"

ALLEGRO_FONT* font_pirulen_32;
ALLEGRO_FONT* font_pirulen_24;
ALLEGRO_SAMPLE* themeMusic = NULL;
ALLEGRO_SAMPLE* settingmus = NULL;
ALLEGRO_SAMPLE* PACMAN_MOVESOUND = NULL;
ALLEGRO_SAMPLE* PACMAN_MOVESOUND2 = NULL;
ALLEGRO_SAMPLE* PACMAN_MOVESOUND3 = NULL;
ALLEGRO_SAMPLE* PACMAN_MOVESOUND4 = NULL;
ALLEGRO_SAMPLE* PACMAN_DEATH_SOUND = NULL;
ALLEGRO_FONT* menuFont = NULL;
ALLEGRO_FONT* power = NULL;
int changed_up =23;
int changed_down = 19;
int changed_right = 4;
int changed_left = 1;
int fontSize = 30;
extern float music_volume;
extern float effect_volume;
bool gameDone = false;


/*
	A way to accelerate is load assets once.
	And delete them at the end.
	This method does provide you better management of memory.
	
*/
void shared_init(void) {
	
	menuFont = load_font("Assets/Minecraft.ttf", fontSize);
	power = load_font("Assets/powertext.ttf",fontSize);
	themeMusic = load_audio("Assets/Music/theme.mp3");
	settingmus = load_audio("Assets/Music/setting.mp3");
	PACMAN_MOVESOUND = load_audio("Assets/Music/pacman-chomp.ogg");
	PACMAN_MOVESOUND2= load_audio("Assets/Music/Power.mp3");
	PACMAN_DEATH_SOUND = load_audio("Assets/Music/pacman_death.ogg");
	PACMAN_MOVESOUND3 = load_audio("Assets/Music/time.ogg");
	PACMAN_MOVESOUND4 = load_audio("Assets/Music/Clock.ogg");
}

void shared_destroy(void) {

	al_destroy_font(menuFont);
	al_destroy_font(power);
	al_destroy_sample(settingmus);
	al_destroy_sample(themeMusic);
	al_destroy_sample(PACMAN_MOVESOUND);
	al_destroy_sample(PACMAN_MOVESOUND2);
	al_destroy_sample(PACMAN_MOVESOUND3);
	al_destroy_sample(PACMAN_MOVESOUND4);
	al_destroy_sample(PACMAN_DEATH_SOUND);
}