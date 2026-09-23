#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_native_dialog.h>
#include <math.h>
#include "scene_menu_object.h"
#include "scene_settings.h"
#include "scene_game.h"
#include "scene_menu.h"
#include "utility.h"
#include "shared.h"

/* Internal Variables*/
static ALLEGRO_BITMAP* gameTitle = NULL;
static ALLEGRO_SAMPLE_ID menuBGM;
static int gameTitleW ;
static int gameTitleH ;

// [HACKATHON 3]
// TARGET : use a clickable button to enter setting scene.
// For `Button` struct(object) is defined in `scene_menu_object.h` and `scene_menu_object.c`
// STRONGLY recommend you trace both of them first. 

// TODO-HACKATHON 3-1: Declare variable for button
// Uncomment and fill the code below
 static Button btnSettings;
 static Button btnHS;
 char input_text[10] = "";
 static int i = 0;
 static bool showBox = false;


void readfile(void);

static void myItoa(int bil, char buff[10]);

static void init() {

	// TODO-HACKATHON 3-2: Create button to settings
	// Uncomment and fill the code below
	btnSettings = button_create(730, 20, 50, 50, "Assets/settings.png", "Assets/settings2.png");
	btnHS = button_create(650, 20, 50, 50, "Assets/hs.png", "Assets/hs1.png");
	gameTitle = load_bitmap("Assets/title.png");
	gameTitleW = al_get_bitmap_width(gameTitle);
	gameTitleH = al_get_bitmap_height(gameTitle);
	stop_bgm(menuBGM);
	menuBGM = play_bgm(themeMusic, music_volume);
	readfile();
	for (int i = 0; i < 5; i++) {
		printf("%s %d\n", hs[i].name, hs[i].score);
	}
}

static void readfile()
{
	FILE* pFile;
	errno_t err = fopen_s(&pFile, "hs.txt", "r");
	if (err != 0) {
		game_abort("error to open hs file\n");
		return NULL;
	}
	for (int i = 0; i < 5; i++) {
		if (fscanf_s(pFile, "%s %d", hs[i].name, 10, &hs[i].score) != 2)
		{
			printf("gagal baca\n");
			fclose(pFile);
			return NULL;
		}
	}
	while (getc(pFile) != '\n') {};
	fclose(pFile);
	
}

static void sorted()
{
	for (int i = 0; i < 5; i++) {
		for (int j = i + 1; j < 6; j++) {
			if (hs[i].score < hs[j].score) {
				HIGHSC temp = hs[i];
				hs[i] = hs[j];
				hs[j] = temp;
			}
		}
	}
}

static int saveToFile()
{
	FILE* file1;
	errno_t result = fopen_s(&file1, "hs.txt", "w+");
	if (result != 0) {
		printf("I failed to opened hs.txt in write mode!\n");
		return NULL;
	}
	for (int i = 0; i < 5; i++) {

		fprintf_s(file1, "%s %d\n", hs[i].name, hs[i].score);
	}
	fclose(file1);
	return 0;
}

static void draw() {

	al_clear_to_color(al_map_rgb(0, 0, 0));

	const float scale = 0.7;
	const float offset_w = (SCREEN_W >> 1) - 0.5 * scale * gameTitleW;
	const float offset_h = (SCREEN_H >> 1) - 0.5 * scale * gameTitleH;

	//draw title image
	al_draw_scaled_bitmap(
		gameTitle,
		0, 0,
		gameTitleW, gameTitleH,
		offset_w, offset_h,
		gameTitleW * scale, gameTitleH * scale,
		0
	);
	if (i > 0) {
		al_draw_text(
			menuFont,
			al_map_rgb(255, 255, 255),
			SCREEN_W / 2,
			SCREEN_H - 150,
			ALLEGRO_ALIGN_CENTER,
			"PRESS <ENTER>"
		);
		al_draw_text(menuFont,
			al_map_rgb(255, 255, 255),
			SCREEN_W / 2,
			SCREEN_H - 150 + 30,
			ALLEGRO_ALIGN_CENTER,
			"or click anywhere"
		);
	}
	al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 110, 650, 0, "Input Name: ");
	al_draw_rectangle(300,645, 700, 680, al_map_rgb(255, 255, 255), 2);
	al_draw_text(menuFont, al_map_rgb(255, 255, 255), 300, 650, 0, input_text);
		if (showBox) {
			al_draw_rectangle(100, 130,375, 325, al_map_rgb(255, 255, 255), 10);
			al_draw_filled_rectangle(100, 130, 375, 325, al_map_rgb(206, 250, 208), 2);
			for (int i = 0; i < 5; i++) {
				char buff[8];
				myItoa(hs[i].score, buff);
				al_draw_textf(power, al_map_rgb(0, 0, 0), 110, 150 + 30 * i, 0, hs[i].name);
				al_draw_textf(power, al_map_rgb(0, 0, 0), 310, 150 + 30 * i, 0, buff);
			}
		}

		// TODO-HACKATHON 3-3: Draw button
		// Uncomment and fill the code below
	drawButton(btnSettings);
	drawButton(btnHS);

}



static void on_mouse_move(int a, int mouse_x, int mouse_y, int f) {
	//	TODO-HACKATHON 3-7: Update button's status(hovered), and utilize the function `pnt_in_rect`, which you just implemented
	//	Uncomment and fill the code below
	 btnSettings.hovered = buttonHover(btnSettings, mouse_x, mouse_y);
	 btnHS.hovered = buttonHover(btnHS, mouse_x, mouse_y);
}


//	TODO-HACKATHON 3-8: When btnSettings clicked, switch to settings scene
//  `game_change_scene` is defined in `game.h`.
//  You can check line 121 `scene_menu.c` to see how to use this function.
//  And find the corresponding function for `scene_setting`
// 	Utilize the member defined in struct `Button`.
//  The logic here is 
//  `if clicked the mouse` && `mouse position is in the area of button`
// 	      `Enter the setting scene`
//	Uncomment and fill the code below

static void on_mouse_down() {
	if (btnSettings.hovered && ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
		game_change_scene(scene_settings_create());
	else if (btnHS.hovered && ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
		showBox = !showBox;
	else if (ALLEGRO_EVENT_MOUSE_BUTTON_DOWN){
		if (i > 0) {
			game_change_scene(scene_main_create());
		}
	}
}


static void destroy() {
	stop_bgm(menuBGM);
	al_destroy_bitmap(gameTitle);
	//	TODO-HACKATHON 3-10: Destroy button images
	//	Uncomment and fill the code below
	al_destroy_bitmap(btnSettings.hovered_img);
	al_destroy_bitmap(btnSettings.default_img);
	al_destroy_bitmap(btnHS.hovered_img);
	al_destroy_bitmap(btnHS.default_img);
	
}


static void myItoa(int bil, char buff[10])
{
	int temp = bil;
	int len = 0;
	while (temp != 0) {
		temp /= 10;
		len++;
	};
	for (int i = len - 1; i >= 0; i--)
	{
		buff[i] = '0' + (bil % 10);
		bil = bil / 10;
	}
	buff[len] = '\0';
}

static void on_key_down(int keycode) {

	if (keycode>=1&&keycode<=26&&i<9) {
			char temp[2] = { (char)(64 + keycode),'\0' };
			strcat_s(input_text, sizeof(input_text), temp);
		i++;
	}
	switch (keycode) {
		case ALLEGRO_KEY_ENTER:
			if (i > 0) {
				strcpy_s(hs[5].name, sizeof(hs[5].name), input_text);
				hs[5].score = 0;
				game_change_scene(scene_main_create());
			}
			break;
		case  ALLEGRO_KEY_BACKSPACE:
			if (strlen(input_text) > 0) {
				input_text[strlen(input_text) - 1] = '\0';
				i--;
			}
			break;
		default:
			break;
	}
}



// TODO-IF: Add more event callback functions such as update, ...

// Functions without 'static', 'extern' prefixes is just a normal
// function, they can be accessed by other files using 'extern'.
// Define your normal function prototypes below.

// The only function that is shared across files.
Scene scene_menu_create(void) {

	Scene scene;
	memset(&scene, 0, sizeof(Scene));
	scene.name = "Menu";
	scene.initialize = &init;
	scene.draw = &draw;
	scene.destroy = &destroy;
	scene.on_key_down = &on_key_down;
	scene.on_mouse_move = &on_mouse_move;
	// TODO-HACKATHON 3-9: Register on_mouse_down.
	// Uncomment the code below.
	
	scene.on_mouse_down = &on_mouse_down;
	
	// -------------------------------------



	// TODO-IF: Register more event callback functions such as keyboard, mouse, ...
	game_log("Menu scene created");
	return scene;
}