#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "shared.h"
#include "utility.h"
#include "scene_game.h"
#include "scene_menu.h"
#include "pacman_obj.h"
#include "ghost.h"
#include "map.h"
#include "scene_settings.h"



#define GHOST_NUM 4

extern const uint32_t GAME_TICK_CD;
extern uint32_t GAME_TICK;
extern ALLEGRO_TIMER* game_tick_timer;
extern ALLEGRO_SAMPLE_ID PACMAN_MOVESOUND_ID;
extern ALLEGRO_SAMPLE_ID PACMAN_MOVESOUND_ID2;
extern ALLEGRO_SAMPLE_ID PACMAN_MOVESOUND_ID3;
extern ALLEGRO_SAMPLE_ID PACMAN_MOVESOUND_ID4;
extern basic_speed;
int game_main_Score = 0;
bool game_over = false;


/* Internal variables*/
ALLEGRO_TIMER* power_up_timer;
const int power_up_duration = 10;
ALLEGRO_TIMER* power_freeze_timer;
const int power_freeze_duration =10;
ALLEGRO_TIMER* power_speed_timer;
const int power_speed_duration =6;
static Pacman* pman;
Map* basic_map;
ALLEGRO_SAMPLE_ID back;
static Ghost** ghosts;
bool debug_mode = false;
bool cheat_mode = false;
bool ghostback = false;
bool stop_ghosts = false;
bool ctrl_pressed = false;
bool inv = false;


/* Declare static function prototypes */
static void init(void);
static void step(void);
static void checkItem(void);
static void status_update(void);
static void update(void);
static void draw(void);
static void printinfo(void);
static void destroy(void);
static void on_key_down(int key_code);
static void on_mouse_down(int btn, int x, int y, int dz);
static void render_init_screen(void);
static void draw_hitboxes(void);
void stopped(Ghost*ghost);
void showVictoryScreen(void);
static void readfile(void);

static void init(void) {
	game_over = false;
	game_main_Score = 0;
	// create map
	basic_map = create_map(NULL);
	//basic_map = create_map("Assets/coba.txt");
	// TODO-GC-read_txt: Create map from .txt file so that you can design your own map!!
	basic_map = create_map("Assets/coba.txt");
	if (!basic_map) {
		game_abort("error on creating map");
	}
	// create pacman
	pman = pacman_create();
	if (!pman) {
		game_abort("error on creating pacman\n");
	}

	// allocate ghost memory
	// TODO-HACKATHON 2-1: Allocate dynamic memory for ghosts array.

	ghosts = (Ghost**)malloc(sizeof(Ghost*) * GHOST_NUM);

	if (!ghosts) {
		game_log("We haven't create any ghosts!\n");
	}
	else {
		// TODO-HACKATHON 2-2: create a ghost.
		// Try to look the definition of ghost_create in ghost.h and figure out what should be placed here.
		for (int i = 0; i < GHOST_NUM; i++) {

			game_log("creating ghost %d\n", i);
			ghosts[i] = ghost_create(i);
			if (!ghosts[i])
				game_abort("error creating ghost\n");

		}
	}
	GAME_TICK = 0;
	render_init_screen();
	back = play_bgm(themeMusic, music_volume/2);
	power_up_timer = al_create_timer(1.0f); // 1 tick per second
	if (!power_up_timer)
		game_abort("Error on create timer\n");
	power_freeze_timer = al_create_timer(1.0f);
	if (!power_freeze_timer)
		game_abort("Error on create timer\n");
	power_speed_timer = al_create_timer(1.0f);
	if (!power_speed_timer)
		game_abort("Error on create timer\n");
	
	return;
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

static void step(void) {
	if (pman->objData.moveCD > 0)
		pman->objData.moveCD -= pman->speed;
	for (int i = 0; i < GHOST_NUM; i++) {
		// important for movement
		if (ghosts[i]->objData.moveCD > 0)
			ghosts[i]->objData.moveCD -= ghosts[i]->speed;
	}
}
static void checkItem(void) {
	int Grid_x = pman->objData.Coord.x, Grid_y = pman->objData.Coord.y;
	if (Grid_y >= basic_map->row_num - 1 || Grid_y <= 0 || Grid_x >= basic_map->col_num - 1 || Grid_x <= 0)
		return;
	// TODO-HACKATHON 1-3: check which item you are going to eat and use `pacman_eatItem` to deal with it.
	
	switch (basic_map->map[Grid_y][Grid_x])
	{
		case '.':
			pacman_eatItem(pman, '.');
			basic_map->map[Grid_y][Grid_x] = ' ';
			game_main_Score += 10;
			basic_map->beansCount -= 1;
			break;
		case 'P':
			// TODO-GC-PB: ease power bean
			 pacman_eatItem(pman,'P');
			 basic_map->map[Grid_y][Grid_x] = ' ';
			 pman->powerUp = true;
			 for (int i = 0; i < GHOST_NUM; i++) {
				 ghost_toggle_FLEE(ghosts[i], true);
			 }
			 game_log("power bean on");
			 if (!al_get_timer_started(power_up_timer))
				 al_start_timer(power_up_timer);
			 else al_set_timer_count(power_up_timer, 0);
			// stop and reset power_up_timer value
			// start the timer
			break;
		case 'F':
			pacman_eatItem(pman, 'F');
			basic_map->map[Grid_y][Grid_x] = ' ';
			game_log("Time Freeze On");
			for (int i = 0; i < GHOST_NUM; i++) {
				stopped(ghosts[i]);
			}
			if (!al_get_timer_started(power_freeze_timer))
				al_start_timer(power_freeze_timer);
			else al_set_timer_count(power_freeze_timer, 0);
			break;
		case 'S':
			pacman_eatItem(pman, 'S');
			basic_map->map[Grid_y][Grid_x] = ' ';
			game_log("Clock Up");
			pman->speed = 4;
			if (!al_get_timer_started(power_speed_timer))
				al_start_timer(power_speed_timer);
			else al_set_timer_count(power_speed_timer, 0);
			break;
		default:
			break;
	}
	
	// TODO-HACKATHON 1-4: erase the item you eat from map
	// Be careful, don't erase the wall block.
	
	
}
static void status_update(void) {
	// TODO-PB: check powerUp duration
	
	if (pman->powerUp)
	{
		if (al_get_timer_count(power_up_timer) > power_up_duration) {
			al_stop_timer(power_up_timer);
			al_set_timer_count(power_up_timer, 0);
			for (int i = 0; i < GHOST_NUM; i++) {
				ghost_toggle_FLEE(ghosts[i], false);
			}
			game_log("power bean off");
		}

	}
	if (al_get_timer_count(power_speed_timer) > power_speed_duration) {

		al_stop_timer(power_speed_timer);
		al_set_timer_count(power_speed_timer, 0);
		pman->speed = basic_speed;
		game_log("Clock Over");
	}
	if (al_get_timer_count(power_freeze_timer) > power_freeze_duration) {

		al_stop_timer(power_freeze_timer);
		al_set_timer_count(power_freeze_timer, 0);
		back = play_bgm(themeMusic, music_volume);
		for (int i = 0; i < GHOST_NUM; i++) {
			stopped2(ghosts[i]);
		}
		game_log("Time Freeze Off");
	}
	for (int i = 0; i < GHOST_NUM; i++) {
		if (ghosts[i]->status == GO_IN){
			continue;
		}
		else if (ghosts[i]->status == FREEDOM)
		{
			// TODO-GC-game_over: use `getDrawArea(..., GAME_TICK_CD)` and `RecAreaOverlap(..., GAME_TICK_CD)` functions to detect if pacman and ghosts collide with each other.
			// And perform corresponding operations.
			// [NOTE] You should have some if-else branch here if you want to implement power bean mode.
			// Uncomment Following Code
			RecArea pmans = getDrawArea((object*)pman,GAME_TICK_CD);
			RecArea ghostArea = getDrawArea((object*)ghosts[i], GAME_TICK_CD);
			if(!cheat_mode &&RecAreaOverlap(&pmans,&ghostArea))
			{
					game_log("collide with ghost\n");
					al_rest(1.0);
					pacman_die();
					game_over = true;
					break; // animation shouldn't be trigger twice.
			}
			
		}
		else if (ghosts[i]->status == FLEE)
		{
			// TODO-GC-PB: if ghost is collided by pacman, it should go back to the cage immediately and come out after a period.
			RecArea pmans = getDrawArea((object*)pman, GAME_TICK_CD);
			RecArea ghostArea = getDrawArea((object*)ghosts[i], GAME_TICK_CD);
			if(!cheat_mode && RecAreaOverlap(&pmans, &ghostArea))
			{
				ghost_collided(ghosts[i]);
				game_main_Score += 20;
			}
			
		}
	}
	//win
	 if (basic_map->beansCount== 0) {
		 game_log("Victory\n");
		stop_bgm(PACMAN_MOVESOUND_ID);
		stop_bgm(PACMAN_MOVESOUND_ID2);
		stop_bgm(PACMAN_MOVESOUND_ID3);
		 stop_bgm(back);
		 hs[5].score = game_main_Score;
		 sorted();
		 saveToFile();
		 showVictoryScreen();
		 game_change_scene(scene_menu_create());
	}


}

static void update(void) {

	if (game_over) {
		// TODO-GC-game_over: start pman->death_anim_counter and schedule a game-over event (e.g change scene to menu) after Pacman's death animation finished
		// hint: refer al_get_timer_started(...), al_get_timer_count(...), al_stop_timer(...), al_rest(...)
		
			// start the timer if it hasn't been started.
			// check timer counter.
			// stop the timer if counter reach desired time.
		stop_bgm(PACMAN_MOVESOUND_ID3);
		stop_bgm(PACMAN_MOVESOUND_ID4);
		stop_bgm(back);
	
		game_log("death animation timer Start\n");
		al_start_timer(pman->death_anim_counter);
		if (al_get_timer_count(pman->death_anim_counter)>14) {
		
			hs[5].score = game_main_Score;
			sorted();
			saveToFile();
			al_set_timer_count(pman->death_anim_counter,0);
			game_change_scene(scene_menu_create());
		}

	
		return;

	}

	step();
	checkItem();
	status_update();
	pacman_move(pman, basic_map);
	for (int i = 0; i < GHOST_NUM; i++) 
		ghosts[i]->move_script(ghosts[i], basic_map, pman);
}

static void draw(void) {

	al_clear_to_color(al_map_rgb(0, 0, 0));

	
	// TODO-GC-scoring: Draw scoreboard, something your may need is sprinf();

	al_draw_textf(menuFont, al_map_rgb(255, 255, 255), 0, 0,
		ALLEGRO_ALIGN_LEFT, "Score: %d", game_main_Score);
	al_draw_textf(power, al_map_rgb(255, 255, 255), 0,700,
		ALLEGRO_ALIGN_LEFT, "Power Up: %d/10 s",al_get_timer_count(power_up_timer));
	al_draw_textf(power, al_map_rgb(255, 255, 255), 0, 750,
		ALLEGRO_ALIGN_LEFT, "Time Freeze: %d/10 s", al_get_timer_count(power_freeze_timer));
	al_draw_textf(power, al_map_rgb(255, 255, 255), 300, 700,
		ALLEGRO_ALIGN_LEFT, "Clock Up: %d/6 s", al_get_timer_count(power_speed_timer));
	if (cheat_mode)al_draw_textf(power, al_map_rgb(255, 255, 255), 0, 800,
		ALLEGRO_ALIGN_LEFT, "Cheat:ON");
	 if (stop_ghosts)al_draw_textf(power, al_map_rgb(255, 255, 255), 0, 850,
		ALLEGRO_ALIGN_LEFT, "Ghost Stop Cheat:ON");
	 if (inv)al_draw_textf(power, al_map_rgb(255, 255, 255), 0, 900,
		ALLEGRO_ALIGN_LEFT, "Go Through Wall:ON");
	if (!cheat_mode)al_draw_textf(power, al_map_rgb(255, 255, 255), 0,800,
			ALLEGRO_ALIGN_LEFT, "Cheat:OFF");
	if (!stop_ghosts)al_draw_textf(power, al_map_rgb(255, 255, 255), 0, 850,
			ALLEGRO_ALIGN_LEFT, "Ghost Stop Cheat:OFF");
	if (!inv)al_draw_textf(power, al_map_rgb(255, 255, 255), 0, 900,
			ALLEGRO_ALIGN_LEFT, "Go Through Wall:OFF");
	
	draw_map(basic_map);

	pacman_draw(pman);
	if (game_over)
		return;
	// no drawing below when game over
	for (int i = 0; i < GHOST_NUM; i++)
		ghost_draw(ghosts[i]);
	
	//debugging mode
	if (debug_mode) {
		draw_hitboxes();
	}

}

static void draw_hitboxes(void) {
	RecArea pmanHB = getDrawArea((object *)pman, GAME_TICK_CD);
	al_draw_rectangle(
		pmanHB.x, pmanHB.y,
		pmanHB.x + pmanHB.w, pmanHB.y + pmanHB.h,
		al_map_rgb_f(1.0, 0.0, 0.0), 2
	);

	for (int i = 0; i < GHOST_NUM; i++) {
		RecArea ghostHB = getDrawArea((object *)ghosts[i], GAME_TICK_CD);
		al_draw_rectangle(
			ghostHB.x, ghostHB.y,
			ghostHB.x + ghostHB.w, ghostHB.y + ghostHB.h,
			al_map_rgb_f(1.0, 0.0, 0.0), 2
		);
	}

}

static void printinfo(void) {
	game_log("pacman:\n");
	game_log("coord: %d, %d\n", pman->objData.Coord.x, pman->objData.Coord.y);
	game_log("PreMove: %d\n", pman->objData.preMove);
	game_log("NextTryMove: %d\n", pman->objData.nextTryMove);
	game_log("Speed: %f\n", pman->speed);
}


static void destroy(void) {
	// TODO-GC-memory: free map array, Pacman and ghosts
	
	free(basic_map->map);
	free(basic_map);
	al_stop_timer(power_speed_timer);
	al_destroy_timer(power_speed_timer);
	al_stop_timer(power_up_timer);
	al_destroy_timer(power_up_timer);
	al_stop_timer(power_freeze_timer);
	al_destroy_timer(power_freeze_timer);
}

static void on_key_down(int key_code) {
	if (key_code == changed_up) {
		pacman_NextMove(pman,UP);
	}
	if (key_code == changed_down) {
		pacman_NextMove(pman, DOWN);
	}
	if (key_code == changed_left) {
		pacman_NextMove(pman, LEFT);
	}
	if (key_code == changed_right) {
		pacman_NextMove(pman, RIGHT);
	}
	switch (key_code)
	{
		// TODO-HACKATHON 1-1: Use allegro pre-defined enum ALLEGRO_KEY_<KEYNAME> to controll pacman movement
		// we provided you a function `pacman_NextMove` to set the pacman's next move direction.
		case ALLEGRO_KEY_LCTRL:
			ctrl_pressed = true;
			break;
		case ALLEGRO_KEY_RCTRL:
			ctrl_pressed = true;
			break;
		case ALLEGRO_KEY_S:
			if (ctrl_pressed) {
				stop_ghosts = !stop_ghosts;
				if (stop_ghosts) {
					printf("GHOST STOPPED\n");
					for (int i = 0;i < GHOST_NUM;i++) {
						stopped(ghosts[i]);
					}
					ctrl_pressed = false;
				}
				else {
					for (int i = 0;i < GHOST_NUM;i++) {
						stopped2(ghosts[i]);
					}
					ctrl_pressed = false;
					printf("GHOST MOVED\n");
				}
				
			}
				break;
		case ALLEGRO_KEY_C:
			cheat_mode = !cheat_mode;
			if (cheat_mode)
				printf("cheat mode on\n");
			else 
				printf("cheat mode off\n");
			break;
		case ALLEGRO_KEY_K:
			ghostback = !ghostback;
			if (ghostback) {
				printf("Ghost Retreat");
				for (int i = 0; i < GHOST_NUM; i++) {
					ghosts[i]->status = GO_IN;
					ghosts[i]->speed = 4;
				}
				ghostback = !ghostback;
			}
			break;
		case ALLEGRO_KEY_G:
			debug_mode = !debug_mode;
			break;
		case ALLEGRO_KEY_L:
			if (ctrl_pressed) {
				inv = !inv;
				if (inv)printf("Can Go Through Wall\n");
				else printf("Can't Go Through Wall\n");
				ctrl_pressed = false;
			}
			break;
	default:
		break;
	}

}



static void on_mouse_down(int btn, int x, int y, int dz) {

	// nothing here

}

static void render_init_screen(void) {
	al_clear_to_color(al_map_rgb(0, 0, 0));

	draw_map(basic_map);
	pacman_draw(pman);
	for (int i = 0; i < GHOST_NUM; i++) {
		ghost_draw(ghosts[i]);
	}

	al_draw_text(
		menuFont,
		al_map_rgb(255, 255, 0),
		425, 425,
		ALLEGRO_ALIGN_CENTER,
		"READY!"
	);

	al_flip_display();
	al_rest(2.0);

}

void showVictoryScreen() {

	al_clear_to_color(al_map_rgb(0, 0, 0));

	al_draw_text(
		menuFont,
		al_map_rgb(255, 255, 255),
		SCREEN_W / 2, SCREEN_H / 2,
		ALLEGRO_ALIGN_CENTER,
		"Congratulations! You Win!"
	);
	al_draw_textf(menuFont, al_map_rgb(255, 255, 255), SCREEN_W / 2, SCREEN_H / 2+50,
		ALLEGRO_ALIGN_CENTER, "Score: %d", game_main_Score);

	al_flip_display();
	al_rest(2.0);
}
// Functions without 'static', 'extern' prefixes is just a normal
// function, they can be accessed by other files using 'extern'.
// Define your normal function prototypes below.

// The only function that is shared across files.
Scene scene_main_create(void) {
	Scene scene;
	memset(&scene, 0, sizeof(Scene));
	scene.name = "Start";
	scene.initialize = &init;	
	scene.update = &update;
	scene.draw = &draw;
	scene.destroy = &destroy;
	scene.on_key_down = &on_key_down;
	scene.on_mouse_down = &on_mouse_down;
	
	game_log("Start scene created");
	return scene;
}
