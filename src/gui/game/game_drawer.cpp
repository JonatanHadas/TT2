#include "game_drawer.h"
#include "upgrade_images.h"
#include "shard_effect.h"

#include "../../utils/utils.h"

#include "../utils/utils.h"

#include "../utils/images.h"

#include "../utils/colors.h"

#include "../utils/fadeout.h"

#include "../../game/logic/geometry.h"

#include "../../game/logic/logic.h"

#include <map>
#include <string>

#define DRAW_SCALE 100

const Number CANNON_IMAGE_WIDTH = Number(30) / 100;
const Number CANNON_IMAGE_LENGTH = Number(54) / 100;

#define _USE_MATH_DEFINES
#include <math.h>
#define RAD2DEG(x) ((x)*180 / M_PI)

static inline double angle(const Point& point){
	
	return RAD2DEG(atan2((float)(double)point.x, (float)(double)-point.y));
}

BoardDrawer::BoardDrawer(GameView* view, const GameSettings& settings) :
	view(view),
	settings(settings),
	circle_texture(nullptr),
	shrapnel_texture(nullptr),
	texture(nullptr) {

}

const int LASER_DECAY_TIME = 10;

constexpr int CIRCLE_RADIUS = 50;
constexpr unsigned int CIRCLE_POINTS = 100;

constexpr int SHRAPNEL_WIDTH = 10;
constexpr int SHRAPNEL_HEIGHT = SHRAPNEL_WIDTH * sqrt(3) / 2;
const SDL_Point SHRAPNEL_CENTER = {
	.x = SHRAPNEL_WIDTH / 2,
	.y = SHRAPNEL_HEIGHT / 3
};

const Texture& get_cannon_image(const TankUpgradeState* upgrade, const TankImage& image){
	if(upgrade == nullptr) return image.cannon;
	
	switch(upgrade->type){
	case Upgrade::Type::GATLING: 
	{
		int index = upgrade->timer % GATLING_IMAGE_CNT;
		if(index < 0) index += GATLING_IMAGE_CNT;
		return image.gatling[index];
	}
	case Upgrade::Type::LASER:
		return image.laser_gun;
	case Upgrade::Type::BOMB:
		return image.thick_cannon;
    case Upgrade::Type::HOMING_MISSILE:
	case Upgrade::Type::RC_MISSILE:
		return image.launcher;
	case Upgrade::Type::MINES:
		return image.mine_off;
	case Upgrade::Type::DEATH_RAY:
		return image.ray_gun[
			upgrade->state == 0 ? 0 : upgrade->state == 2 ? RAY_GUN_IMAGE_CNT - 1 :
			RAY_GUN_IMAGE_CNT - (upgrade->timer * (RAY_GUN_IMAGE_CNT - 1) / DEATH_RAY_LOAD_TIME) - 1
		];
	default:
		return image.cannon;
	}
}

void BoardDrawer::initialize(SDL_Renderer* renderer){
	if(circle_texture == nullptr){
		circle_texture = make_unique<Texture>(renderer,
			SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
			CIRCLE_RADIUS * 2, CIRCLE_RADIUS * 2
		);
		
		circle_texture->do_with_texture(renderer, [&](){
			SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
			SDL_RenderClear(renderer);
			
			vector<SDL_Vertex> vertices;
			vector<int> indices;
			vertices.push_back({
				.position = { .x = CIRCLE_RADIUS, .y = CIRCLE_RADIUS },
				.color = { .r = 255, .g = 255, .b = 255, .a = 255 },
				.tex_coord = { .x = 0, .y = 0 }
			});
			for(int i = 0; i < CIRCLE_POINTS; i++){
				double angle = 2 * M_PI * i / CIRCLE_POINTS;
				vertices.push_back({
					.position = { .x = CIRCLE_RADIUS * (float)(1 + cos(angle)), .y = CIRCLE_RADIUS * (float)(1 + sin(angle)) },
					.color = { .r = 255, .g = 255, .b = 255, .a = 255 },
					.tex_coord = { .x = 0, .y = 0 }
				});
				indices.push_back(0);
				indices.push_back(i + 1);
				indices.push_back((i + 1) % CIRCLE_POINTS + 1);
			}
			SDL_RenderGeometry(
				renderer, NULL,
				&vertices[0], vertices.size(),
				&indices[0], indices.size()
			);
		});
		
		SDL_SetTextureBlendMode(circle_texture->get(), SDL_BLENDMODE_BLEND);
	}
	if(shrapnel_texture == nullptr){
		shrapnel_texture = make_unique<Texture>(renderer,
			SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
			SHRAPNEL_WIDTH, SHRAPNEL_HEIGHT
		);
		
		shrapnel_texture->do_with_texture(renderer, [&](){
			SDL_SetRenderDrawColor(renderer, 0, 0 ,0 ,0);
			SDL_RenderClear(renderer);
			
			SDL_Vertex vertices[] = {
				{
					.position = { .x = 0, .y = 0 },
					.color = { .r = 0, .g = 0, .b = 0, .a = 255 },
					.tex_coord = { .x = 0, .y = 0 }
				},
				{
					.position = { .x = SHRAPNEL_WIDTH, .y = 0 },
					.color = { .r = 0, .g = 0, .b = 0, .a = 255 },
					.tex_coord = { .x = 0, .y = 0 }
				},
				{
					.position = { .x = SHRAPNEL_WIDTH / 2, .y = SHRAPNEL_HEIGHT },
					.color = { .r = 0, .g = 0, .b = 0, .a = 255 },
					.tex_coord = { .x = 0, .y = 0 }
				}
			};
			
			SDL_RenderGeometry(renderer, NULL, vertices, 3, NULL, 3);
		});
		
		SDL_SetTextureBlendMode(shrapnel_texture->get(), SDL_BLENDMODE_BLEND);
	}
	if(tank_images.empty()){
		for(int color: settings.colors){
			tank_images.push_back(TANK_TEXTURES[color]->get_tank_image(renderer));
		}
	}
}

void BoardDrawer::resize_canvas(SDL_Renderer* renderer){
	if(
		texture == nullptr ||
		maze_w != view->get_maze().get_w() ||
		maze_h != view->get_maze().get_h()
	) {
		int texture_w = (view->get_maze().get_w() + 2*WALL_WIDTH) * DRAW_SCALE;
		int texture_h = (view->get_maze().get_h() + 2*WALL_WIDTH) * DRAW_SCALE;
		texture = make_unique<Texture>(renderer,
			SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
			texture_w, texture_h
		);
		laser_layer = make_unique<Texture>(renderer,
			SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
			texture_w, texture_h
		);
		SDL_SetTextureBlendMode(laser_layer->get(), SDL_BLENDMODE_BLEND);
		maze_w = view->get_maze().get_w();
		maze_h = view->get_maze().get_h();
        
        background_effects.clear();
        mine_effects.clear();
	}
}

void BoardDrawer::draw_background(SDL_Renderer* renderer){
	SDL_SetRenderDrawColor(renderer, board_color.r, board_color.g, board_color.b, board_color.a);
	SDL_RenderClear(renderer);
}

void BoardDrawer::draw_maze(SDL_Renderer* renderer){
	SDL_SetRenderDrawColor(renderer, wall_color.r, wall_color.g, wall_color.b, wall_color.a);
	SDL_Rect rect;
	rect.w = (2 * WALL_WIDTH + 1) * DRAW_SCALE;
	rect.h = 2 * WALL_WIDTH * DRAW_SCALE;
	for(int x = 0; x < view->get_maze().get_w(); x++){
		rect.x = x * DRAW_SCALE;
		for(int y = 0; y <= view->get_maze().get_h(); y++){
			rect.y = y * DRAW_SCALE;
			if(view->get_maze().has_hwall_below(x, y - 1)) SDL_RenderFillRect(renderer, &rect);
		}
	}
	rect.w = 2 * WALL_WIDTH * DRAW_SCALE;
	rect.h = (2 * WALL_WIDTH + 1) * DRAW_SCALE;
	for(int x = 0; x <= view->get_maze().get_w(); x++){
		rect.x = x * DRAW_SCALE;
		for(int y = 0; y < view->get_maze().get_h(); y++){
			rect.y = y * DRAW_SCALE;
			if(view->get_maze().has_vwall_right(x - 1, y)) SDL_RenderFillRect(renderer, &rect);
		}
	}
}

void BoardDrawer::draw_upgrades(SDL_Renderer* renderer){
	SDL_Rect upgrade_rect;
	upgrade_rect.w = upgrade_rect.h = UPGRADE_SIZE * DRAW_SCALE;
	for(const auto& upgrade: view->get_upgrades()){
		upgrade_rect.x = DRAW_SCALE * (upgrade->x + Number(1) / 2 + WALL_WIDTH ) - upgrade_rect.w / 2;
		upgrade_rect.y = DRAW_SCALE * (upgrade->y + Number(1) / 2 + WALL_WIDTH ) - upgrade_rect.h / 2;
		
		SDL_RenderCopyEx(
			renderer,
			UPGRADE_IMAGES.at(upgrade->type)->get(),
			NULL, &upgrade_rect,
			angle(UPGRADE_ROTATION) - 90, NULL,
			SDL_FLIP_NONE
		);
	}
}

void BoardDrawer::draw_shots(SDL_Renderer* renderer){
	auto shots = view->get_shots();
	for(const auto& shot: shots){
		switch(shot.state.type){
		case ShotDetails::Type::ROUND:
			{
				SDL_Rect shot_rect;
				shot_rect.w = shot_rect.h = DRAW_SCALE * shot.state.radius * 2;
				
				shot_rect.x = DRAW_SCALE * (shot.state.position.x + WALL_WIDTH)- shot_rect.w / 2;
				shot_rect.y = DRAW_SCALE * (shot.state.position.y + WALL_WIDTH)- shot_rect.h / 2;
				
				SDL_SetTextureColorMod(circle_texture->get(), 0, 0, 0);
				SDL_SetTextureAlphaMod(circle_texture->get(), 255);
				
				SDL_RenderCopy(renderer, circle_texture->get(), NULL, &shot_rect);
			}
			break;
		case ShotDetails::Type::LASER:
			if(lasers.count(shot.id) == 0) lasers.insert({shot.id, {
				.start = 0,
				.path = deque<vector<TimePoint>>(),
				.position = shot.state.position,
				.color = tank_images[shot.state.owner].texture.random_color()
			}});
			lasers[shot.id].path.push_front(shot.path);
			lasers[shot.id].position = shot.state.position;
			lasers[shot.id].start = 0;
			break;
		}
	}
	
	draw_lasers(renderer);
}

void BoardDrawer::draw_lasers(SDL_Renderer* renderer){
    draw_laser_guides(renderer);

	set<int> finished_lasers;
	for(auto& [id, laser]: lasers){
		laser_layer->do_with_texture(renderer, [&](){
			SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
			SDL_RenderClear(renderer);
			
			SDL_Color color;
			color.r = laser.color.r;
			color.g = laser.color.g;
			color.b = laser.color.b;
			color.a = (int)(255 * (1 - (laser.start / LASER_DECAY_TIME)));

			vector<SDL_Vertex> vertices;
			vector<int> indices;
			Point last = laser.position;

			int i = 0;
			for(
				Number start = laser.start;
				i < laser.path.size() && start < LASER_DECAY_TIME;
				start += laser.path[i++][0].time
			){
				for(int j = laser.path[i].size() - 1; j >= 0; j--){
					indices.push_back(vertices.size());
					indices.push_back(vertices.size() + 1);
					indices.push_back(vertices.size() + 2);
					indices.push_back(vertices.size() + 1);
					indices.push_back(vertices.size() + 2);
					indices.push_back(vertices.size() + 3);

					auto direction = laser.path[i][j].point - last;
					normalize(direction);
					direction *= LASER_RADIUS;
					vertices.push_back({
						.position = {
							.x = (float)(double)(DRAW_SCALE * (WALL_WIDTH + last.x + direction.y)),
							.y = (float)(double)(DRAW_SCALE * (WALL_WIDTH + last.y - direction.x))
						},
						.color = color,
						.tex_coord = { .x = 0, .y = 0 }
					});
					vertices.push_back({
						.position = {
							.x = (float)(double)(DRAW_SCALE * (WALL_WIDTH + last.x - direction.y)),
							.y = (float)(double)(DRAW_SCALE * (WALL_WIDTH + last.y + direction.x))
						},
						.color = color,
						.tex_coord = { .x = 0, .y = 0 }
					});
					
					if(start + laser.path[i][j].time > LASER_DECAY_TIME){
						color.a = 0;
					}
					else{
						color.a = (int)(255 * (1 - (start + laser.path[i][j].time) / LASER_DECAY_TIME));
					}
					last = laser.path[i][j].point;
					
					vertices.push_back({
						.position = {
							.x = (float)(double)(DRAW_SCALE * (WALL_WIDTH + last.x + direction.y)),
							.y = (float)(double)(DRAW_SCALE * (WALL_WIDTH + last.y - direction.x))
						},
						.color = color,
						.tex_coord = { .x = 0, .y = 0 }
					});
					vertices.push_back({
						.position = {
							.x = (float)(double)(DRAW_SCALE * (WALL_WIDTH + last.x - direction.y)),
							.y = (float)(double)(DRAW_SCALE * (WALL_WIDTH + last.y + direction.x))
						},
						.color = color,
						.tex_coord = { .x = 0, .y = 0 }
					});
					
					if(start + laser.path[i][j].time > LASER_DECAY_TIME) break;
				}
			}
			if(i == 0) finished_lasers.insert(id);
			while(laser.path.size() > i) laser.path.pop_back();
			
			SDL_RenderGeometry(
				renderer, NULL,
				&vertices[0], vertices.size(),
				&indices[0], indices.size()
			);
			
			laser.start++;
		});
		
		SDL_RenderCopy(renderer, laser_layer->get(), NULL, NULL);
	}
	for(int id: finished_lasers){
		lasers.erase(id);
	}
}

const Number LASER_GUIDE_POINT_LENGTH = Number(1)/30;
const Number LASER_GUIDE_POINT_DISTANCE = Number(1)/10;
const int LASER_GUIDE_CYCLE_STEPS = 5;
const int LASER_GUIDE_ALPHA = 128;

static void get_laser_guide_vertices(const vector<TimePoint>& collisions, Number start, const TankTexture& texture, vector<SDL_Vertex>& vertices, vector<int>& indices){
    SDL_Color color = texture.random_color();
    color.a = LASER_GUIDE_ALPHA;
    
    for(int i = 0; i + 1 < collisions.size(); i++){
        auto vec = collisions[i+1].point - collisions[i].point;
        Point width = {.x = -vec.y, .y = vec.x };
        normalize(width);
        width *= LASER_RADIUS;

        Number current_length = length(vec);
        if(current_length == 0) continue;
        normalize(vec);
        while(true){
            if(start > current_length){
                start -= current_length;
                break;
            }
            if(start > -LASER_GUIDE_POINT_LENGTH){
                auto current = collisions[i].point;
                if(start >= 0) current += vec * start;
                
                indices.push_back(vertices.size());
                indices.push_back(vertices.size() + 1);
                indices.push_back(vertices.size() + 2);
                indices.push_back(vertices.size() + 1);
                indices.push_back(vertices.size() + 2);
                indices.push_back(vertices.size() + 3);
                
                vertices.push_back({
                    .position = {
                        .x = (float)(double)(DRAW_SCALE * (WALL_WIDTH + current.x + width.x)),
                        .y = (float)(double)(DRAW_SCALE * (WALL_WIDTH + current.y + width.y))
                    },
                    .color = color,
                    .tex_coord = { .x = 0., .y = 0. }
                });
                vertices.push_back({
                    .position = {
                        .x = (float)(double)(DRAW_SCALE * (WALL_WIDTH + current.x - width.x)),
                        .y = (float)(double)(DRAW_SCALE * (WALL_WIDTH + current.y - width.y))
                    },
                    .color = color,
                    .tex_coord = { .x = 0., .y = 0. }
                });
                
                bool finished = start + LASER_GUIDE_POINT_LENGTH > current_length;
                current = finished ? collisions[i + 1].point : current + vec * LASER_GUIDE_POINT_LENGTH;

                vertices.push_back({
                    .position = {
                        .x = (float)(double)(DRAW_SCALE * (WALL_WIDTH + current.x + width.x)),
                        .y = (float)(double)(DRAW_SCALE * (WALL_WIDTH + current.y + width.y))
                    },
                    .color = color,
                    .tex_coord = { .x = 0., .y = 0. }
                });
                vertices.push_back({
                    .position = {
                        .x = (float)(double)(DRAW_SCALE * (WALL_WIDTH + current.x - width.x)),
                        .y = (float)(double)(DRAW_SCALE * (WALL_WIDTH + current.y - width.y))
                    },
                    .color = color,
                    .tex_coord = { .x = 0., .y = 0. }
                });
                if(finished){
                    start -= current_length;
                    break;
                }
            }

            start += LASER_GUIDE_POINT_DISTANCE;
            color = texture.random_color();
            color.a = LASER_GUIDE_ALPHA;
        }
    }
}

void BoardDrawer::draw_laser_guides(SDL_Renderer* renderer){
    auto states = view->get_states();

    vector<const TankState*> tanks;
    for(const auto& tank: states) tanks.push_back(&tank.state);
    
    for(int i = 0; i < states.size(); i++){
        const auto& tank = states[i];
        if(
            tank.upgrade == nullptr ||
            tank.upgrade->type != Upgrade::Type::LASER ||
            tank.upgrade->state != 0
        ) continue;
                
        ShotDetails guide(
			tank.state.position + tank.state.direction * CANNON_LENGTH,
			tank.state.direction * LASER_GUIDE_LENGTH,
			LASER_RADIUS, 1, ShotDetails::Type::LASER,
			i
		);
        
        int ignored = i;
        vector<TimePoint> collisions;
        advance_shot(guide, view->get_maze(), tanks, ignored, collisions);
        collisions.push_back({ .point = guide.position, .time = 1 });
        
        SDL_Color color = tank_images[i].texture.random_color();
        
        vector<SDL_Vertex> vertices;
        vector<int> indices;
        
        Number cycle_position = Number(time % LASER_GUIDE_CYCLE_STEPS) / LASER_GUIDE_CYCLE_STEPS;
        get_laser_guide_vertices(
            collisions,
            (cycle_position - 1) * LASER_GUIDE_POINT_DISTANCE,
            tank_images[i].texture,
            vertices, indices
        );
        get_laser_guide_vertices(
            collisions,
            -cycle_position * LASER_GUIDE_POINT_DISTANCE,
            tank_images[i].texture,
            vertices, indices
        );

        laser_layer->do_with_texture(renderer, [&](){
			SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
			SDL_RenderClear(renderer);

            SDL_RenderGeometry(
				renderer, NULL,
				&vertices[0], vertices.size(),
				&indices[0], indices.size()
			);
        });

		SDL_RenderCopy(renderer, laser_layer->get(), NULL, NULL);
    }
}

void BoardDrawer::draw_shrapnel(SDL_Renderer* renderer){
	for(auto shrapnel: view->get_shrapnels()){
		auto fraction = get_shrapnel_way(shrapnel->timer);

		int alpha = 255 * (1 - fraction);
		if(alpha > 255) alpha = 255;
		if(alpha < 0) alpha = 0;
		SDL_SetTextureAlphaMod(shrapnel_texture->get(), alpha);

		if(fraction > shrapnel->collision) fraction = shrapnel->collision;		
		Point position = shrapnel->details.start + shrapnel->details.distance * fraction;
		
		SDL_Rect rect;
		rect.w = SHRAPNEL_WIDTH;
		rect.h = SHRAPNEL_HEIGHT;
		rect.x = DRAW_SCALE * (WALL_WIDTH + position.x) - SHRAPNEL_CENTER.x;
		rect.y = DRAW_SCALE * (WALL_WIDTH + position.y) - SHRAPNEL_CENTER.y;
		
		int start_angle = (
			shrapnel->details.start.x * 6716513 +
			shrapnel->details.start.y * 3465489 +
			shrapnel->details.distance.x * 9835691 +
			shrapnel->details.distance.y * 3519876
		);  // Consistent pseudo random
		
		SDL_RenderCopyEx(
			renderer, shrapnel_texture->get(),
			NULL, &rect,
			(start_angle % 360) + (fraction * 360),
			&SHRAPNEL_CENTER, SDL_FLIP_NONE
		);
	}
}

void BoardDrawer::draw_tanks(SDL_Renderer* renderer){
	auto tank_states = view->get_states();
	for(int i = 0; i < tank_states.size(); i++){
		if(!tank_states[i].state.alive) continue;
		
		Number draw_x = (tank_states[i].state.position.x + WALL_WIDTH) * DRAW_SCALE;
		Number draw_y = (tank_states[i].state.position.y + WALL_WIDTH) * DRAW_SCALE;
		auto direction = angle(tank_states[i].state.direction);
		
		SDL_Rect tank_rect;
		tank_rect.w = DRAW_SCALE * TANK_WIDTH;
		tank_rect.h = DRAW_SCALE * TANK_LENGTH;
		tank_rect.x = draw_x - tank_rect.w / 2;
		tank_rect.y = draw_y - tank_rect.h / 2;
		
		SDL_RenderCopyEx(
			renderer,
			tank_images[i].body.get(),
			NULL, &tank_rect,
			direction, NULL,
			SDL_FLIP_NONE
		);
		
		tank_rect.w = DRAW_SCALE * CANNON_IMAGE_WIDTH;
		tank_rect.h = DRAW_SCALE * CANNON_IMAGE_LENGTH;
        if(tank_states[i].upgrade != nullptr && tank_states[i].upgrade->type == Upgrade::Type::MINES){
            tank_rect.w = tank_rect.h = 2 * DRAW_SCALE * MINE_SIZE;
        }
        
		tank_rect.x = draw_x - tank_rect.w / 2;
		tank_rect.y = draw_y - tank_rect.h / 2;

        const auto& cannon_image = get_cannon_image(tank_states[i].upgrade, tank_images[i]);
        SDL_SetTextureAlphaMod(cannon_image.get(), 255);

		SDL_RenderCopyEx(
			renderer,
			cannon_image.get(),
			NULL, &tank_rect,
			direction, NULL,
			SDL_FLIP_NONE
		);
		
		if(tank_states[i].upgrade != nullptr){
			switch(tank_states[i].upgrade->type){
            case Upgrade::Type::HOMING_MISSILE:
			case Upgrade::Type::RC_MISSILE:
				if(tank_states[i].upgrade->state) break;
				tank_rect.w = DRAW_SCALE * MISSILE_WIDTH;
				tank_rect.h = DRAW_SCALE * MISSILE_LENGTH;
				tank_rect.x = draw_x + DRAW_SCALE * MISSILE_LAUNCHER_LENGTH * tank_states[i].state.direction.x - tank_rect.w / 2;
				tank_rect.y = draw_y + DRAW_SCALE * MISSILE_LAUNCHER_LENGTH * tank_states[i].state.direction.y - tank_rect.h / 2;
				
				SDL_RenderCopyEx(
					renderer,
					tank_images[i].missile.get(),
					NULL, &tank_rect,
					direction, NULL,
					SDL_FLIP_NONE
				);
				break;
			}
		}
	}
}

void BoardDrawer::draw_missiles(SDL_Renderer* renderer){
	for(const auto& missile: view->get_missiles()){
		SDL_Rect missile_rect;
		missile_rect.w = DRAW_SCALE * MISSILE_WIDTH;
		missile_rect.h = DRAW_SCALE * MISSILE_LENGTH;
		missile_rect.x = (missile.state.position.x + WALL_WIDTH) * DRAW_SCALE - missile_rect.w / 2;
		missile_rect.y = (missile.state.position.y + WALL_WIDTH) * DRAW_SCALE - missile_rect.h / 2;
		
		SDL_RenderCopyEx(
			renderer,
			tank_images[missile.state.owner].missile.get(),
			NULL, &missile_rect,
			angle(missile.state.direction), NULL,
			SDL_FLIP_NONE
		);
	}			
}

static inline SDL_FPoint convert(const Point& point){
	return {
		.x = (float)(double)(DRAW_SCALE * (WALL_WIDTH + point.x)),
		.y = (float)(double)(DRAW_SCALE * (WALL_WIDTH + point.y))
	};
}

const float DEATH_RAY_SPEED = 0.05;
const float DEATH_RAY_STRECH = 0.05;

void BoardDrawer::draw_death_rays(SDL_Renderer* renderer){
	vector<SDL_Vertex> vertices;
	vector<int> indices;
	for(const auto& death_ray: view->get_death_rays()){
		float tex_y = death_ray.timer * DEATH_RAY_SPEED;
		while(tex_y > 0.5) tex_y -= 0.5;
		for(int i = 0, j = 0; i < death_ray.path.path.size(); i++, j++, tex_y += DEATH_RAY_STRECH){
			Point direction = { .x = 0, .y = 0 };
			if(i > 0){
				direction += death_ray.path.path[i] - death_ray.path.path[i-1];
				indices.push_back(2*j - 2);
				indices.push_back(2*j - 1);
				indices.push_back(2*j);
				indices.push_back(2*j - 1);
				indices.push_back(2*j + 1);
				indices.push_back(2*j);
			}
			if(i < death_ray.path.path.size() - 1){
				direction += death_ray.path.path[i+1] - death_ray.path.path[i];
			}
			normalize(direction);
			direction *= DEATH_RAY_WIDTH;
			Point normal = { .x = direction.y, .y = -direction.x };

			vertices.push_back({
				.position = convert(death_ray.path.path[i] + normal),
				.color = { .r = 255, .g = 255, .b = 255, .a = 255 },
				.tex_coord = {
					.x = 0,
					.y = 1 - tex_y,
				},
			});
			vertices.push_back({
				.position = convert(death_ray.path.path[i] - normal),
				.color = { .r = 255, .g = 255, .b = 255, .a = 255 },
				.tex_coord = {
					.x = 1,
					.y = 1 - tex_y,
				},
			});
			if(tex_y > 0.5){
				j++;
				tex_y -= 0.5;
				vertices.push_back({
					.position = convert(death_ray.path.path[i] + normal),
					.color = { .r = 255, .g = 255, .b = 255, .a = 255 },
					.tex_coord = {
						.x = 0,
						.y = 1 - tex_y,
					},
				});
				vertices.push_back({
					.position = convert(death_ray.path.path[i] - normal),
					.color = { .r = 255, .g = 255, .b = 255, .a = 255 },
					.tex_coord = {
						.x = 1,
						.y = 1 - tex_y,
					},
				});
			}
		}
		SDL_RenderGeometry(
			renderer,
			tank_images[death_ray.path.owner].death_ray.get(),
			&vertices[0], vertices.size(),
			&indices[0], indices.size()
		);
	}
}

void BoardDrawer::draw_mines(SDL_Renderer* renderer){
	for(const auto& mine: view->get_mines()){
		Texture* mine_texture;
		
		switch(mine.state){
			case MineState::PRESSED:
				mine_texture = &tank_images[mine.details.owner].mine_off;
				break;
			case MineState::COUNTING:
				mine_texture = &tank_images[mine.details.owner].mine_on;
				break;
			default:
				continue;
		}
		
		SDL_Rect rect;
		rect.w = 2 * DRAW_SCALE * MINE_SIZE;
		rect.h = 2 * DRAW_SCALE * MINE_SIZE;
		rect.x = DRAW_SCALE * (WALL_WIDTH + mine.details.position.x) - rect.w/2;
		rect.y = DRAW_SCALE * (WALL_WIDTH + mine.details.position.y) - rect.h/2;
		
        SDL_SetTextureAlphaMod(mine_texture->get(), 255);
        
		SDL_RenderCopyEx(
			renderer,
			mine_texture->get(),
			NULL, &rect,
			angle(mine.details.direction), NULL,
			SDL_FLIP_NONE
		);
	}
}


void BoardDrawer::draw(SDL_Renderer* renderer){
	resize_canvas(renderer);
	initialize(renderer);
		
	texture->do_with_texture(renderer, [&](){
		draw_background(renderer);
        mine_effects.draw(renderer);
		draw_mines(renderer);
		draw_upgrades(renderer);
        background_effects.draw(renderer);
		draw_maze(renderer);
		draw_shots(renderer);
		draw_shrapnel(renderer);
		draw_death_rays(renderer);
		draw_tanks(renderer);
		draw_missiles(renderer);
        smoke_effects.draw(renderer);
        shard_effects.draw(renderer);
	});
}

const int MISSILE_TRAIL_PER_STEP = 1;
const int MISSILE_TRAIL_TTL = 30;
const Number MISSILE_TRAIL_DISTANCE = Number(1)/5;
const Number MISSILE_TRAIL_NOISE = Number(1)/10;
const Number MISSILE_TRAIL_SIZE = Number(1)/20;

void BoardDrawer::step(){
    time++;
    background_effects.step();
    mine_effects.step();
    smoke_effects.step();
    shard_effects.step();
    
    for(const auto& missile: view->get_missiles()){
        Point start = missile.state.position - (missile.state.direction * MISSILE_LENGTH / 2);

        SDL_Rect rect;
        rect.w = rect.h = 2 * DRAW_SCALE * MISSILE_TRAIL_SIZE;
        rect.x = DRAW_SCALE * (WALL_WIDTH + start.x) - rect.w/2;
        rect.y = DRAW_SCALE * (WALL_WIDTH + start.y) - rect.h/2;

        for(int i = 0; i < MISSILE_TRAIL_PER_STEP; i++){
        
            Point end = { .x = -MISSILE_LAUNCHER_LENGTH, .y = MISSILE_TRAIL_NOISE * Number::random(-1, 1) };
            end = start + rotate(end, missile.state.direction);

            SDL_Point dest = {
                .x = DRAW_SCALE * (WALL_WIDTH + end.x) - rect.w/2,
                .y = DRAW_SCALE * (WALL_WIDTH + end.y) - rect.h/2
            };
            
            SDL_Color color = {128, 128, 128, 255};
            if(missile.target != -1){
                color = tank_images[missile.target].texture.random_color();
            }
            color.a = 128;
            
            background_effects.add_effect(make_unique<SimpleFadeout>(
                *circle_texture,
                rect,
                MISSILE_TRAIL_TTL,
                color,
                &dest
            ));
        }
    }
}

const int MINE_PLACE_TIME = 10;

void BoardDrawer::round_started(){
    background_effects.clear();
    mine_effects.clear();
    smoke_effects.clear();
    shard_effects.clear();
}

static const int MIN_SHARD_NUMBER = 7;
static const int MAX_SHARD_NUMBER = 10;

void BoardDrawer::player_died(int player){
    int num = rand_range(MIN_SHARD_NUMBER, MAX_SHARD_NUMBER + 1);
    auto start = (view->get_states()[player].state.position + Point({ .x = WALL_WIDTH, .y = WALL_WIDTH })) * DRAW_SCALE;

    for(int i = 0; i < num; i++){
        shard_effects.add_effect(make_unique<ShardEffect>(
            start, DRAW_SCALE,
            tank_images[player],
            *circle_texture, smoke_effects
        ));
    }
}

static const Number DUST_RADIUS = Number(1)/30;
static const Number DUST_DISTANCE = Number(10);
static const int DUST_TTL = 10;
static const SDL_Color DUST_COLOR = { .r = 128, .g = 128, .b = 128, .a = 128 };

void BoardDrawer::player_stuck(int player, const Number& friction){
    const auto& tank = view->get_states()[player].state;
    
    int sign = (friction > 0) ? 1 : -1;
    auto start = tank.position - tank.direction * sign * (TANK_LENGTH/2 - DUST_RADIUS);
    start += Point({ .x = -tank.direction.y, .y = tank.direction.x }) * (TANK_WIDTH/2 - DUST_RADIUS) * Number::random(-1,1);
    
    auto end = start - tank.direction * DUST_DISTANCE * friction;
    
    SDL_Rect rect;
    rect.h = rect.w = 2 * DRAW_SCALE * DUST_RADIUS;
    rect.x = DRAW_SCALE * (WALL_WIDTH + start.x) - rect.w/2;
    rect.y = DRAW_SCALE * (WALL_WIDTH + start.y) - rect.h/2;
    
    SDL_Point end_pos = {
        .x = DRAW_SCALE * (WALL_WIDTH + end.x) - rect.w/2,
        .y = DRAW_SCALE * (WALL_WIDTH + end.y) - rect.h/2
    };
    
    background_effects.add_effect(make_unique<SimpleFadeout>(
        *circle_texture, rect,
        DUST_TTL, DUST_COLOR,
        &end_pos
    ));
}

void BoardDrawer::mine_placed(const MineDetails& mine){
    SDL_Rect rect;
    rect.w = rect.h = 2 * MINE_SIZE * DRAW_SCALE;
    const auto& tank_position = view->get_states()[mine.owner].state.position;
    rect.x = DRAW_SCALE * (WALL_WIDTH + tank_position.x) - rect.w/2;
    rect.y = DRAW_SCALE * (WALL_WIDTH + tank_position.y) - rect.h/2;
    
    SDL_Point end = {
        .x = DRAW_SCALE * (WALL_WIDTH + mine.position.x) - rect.w/2,
        .y = DRAW_SCALE * (WALL_WIDTH + mine.position.y) - rect.h/2
    };
    
    mine_effects.add_effect(make_unique<RotatedFadeout>(
        tank_images[mine.owner].mine_off,
        rect,
        MINE_PLACE_TIME,
        angle(mine.direction), SDL_FLIP_NONE,
        COLOR_NONE,
        &end
    ));
}

const int BROADCAST_TIME = 20;
const Number BROADCAST_SIZE = 1;

void BoardDrawer::missile_timer(const MissileDetails& missile, int target){
    if(target != -1) return;
    
    const auto& tank_position = view->get_states()[missile.owner].state.position;
    SDL_Rect rect;
    rect.w = rect.h = 0;
    rect.x = DRAW_SCALE * (WALL_WIDTH + tank_position.x);
    rect.y = DRAW_SCALE * (WALL_WIDTH + tank_position.y);
    
    int final_size = DRAW_SCALE * BROADCAST_SIZE;
    
    SDL_Point end = { .x = rect.x - final_size, .y = rect.y - final_size };
    
    background_effects.add_effect(make_unique<RotatedFadeout>(
        tank_images[missile.owner].broadcast,
        rect,
        BROADCAST_TIME,
        angle(missile.position - tank_position) - 90, SDL_FLIP_NONE,
        COLOR_NONE,
        &end,
        2*final_size, 2*final_size
    ));    
}

Texture& BoardDrawer::get_texture() const{
	return *texture;
}

const TankImage& BoardDrawer::get_tank_image(int index) const{
    return tank_images[index];
}

GameDrawer::GameDrawer(GameView* view, GameEventListenerHub* listener_hub, const GameSettings& settings) :
	view(view),
    listener_hub(listener_hub),
	settings(settings),
	board_drawer(view, settings),
    teams(settings.get_team_num()),
    last_scores(settings.get_team_num(), 0),
    scores(settings.get_team_num()),
    names(settings.get_team_num()),
	is_initialized(false) {
        
    listener_hub->add_listener(&board_drawer);
		
    auto player_teams = settings.get_teams();
	for(int player = 0; player < player_teams.size(); player++){
        teams[player_teams[player]].push_back(player);
    }
}

GameDrawer::~GameDrawer(){
    listener_hub->remove_listener(&board_drawer);
}

static string default_name(const char* type, int index){
	char name[50];
	snprintf(name, 50, "%s-%d", type, index);
	return name;
}

static const auto& SCORE_FONT = register_font(40);
static const auto& NAME_FONT = register_font(25);

void GameDrawer::init(SDL_Renderer* renderer){
	if(!is_initialized){
		SDL_GetRendererOutputSize(renderer, &screen_width, &screen_height);

		SDL_RenderSetLogicalSize(renderer, screen_width, screen_height);
        
        score_font = make_unique<Font>(*SCORE_FONT, screen_height * 0.05);
        
        Font name_font(*NAME_FONT, screen_height * 0.03);
        if(settings.using_teams){
            for(int team; team < settings.get_team_num(); team++){
                team_names.push_back(Msg(
                    settings.team_names[team].size() > 0 ? settings.team_names[team] : default_name("team", team),
                    text_color, name_font,
                    renderer
                ));
            }
        }
        for(int team = 0; team < teams.size(); team++){
            for(int player: teams[team]){
                names[team].push_back(Msg(
                    settings.names[player].size() > 0 ? settings.names[player] : default_name("player", player),
                    text_color, name_font,
                    renderer
                ));
            }
        }

		is_initialized = true;		
	}
}

void GameDrawer::draw(SDL_Renderer* renderer){
	init(renderer);

	SDL_SetRenderDrawColor(renderer, bg_color.r, bg_color.g, bg_color.b, bg_color.a);
	SDL_RenderClear(renderer);
	
	board_drawer.draw(renderer);
	SDL_Rect board_rect;
	int w, h;
	SDL_QueryTexture(board_drawer.get_texture().get(), NULL, NULL, &w, &h);
	
    rescale(
        (board_rect.w = w), (board_rect.h = h),
        screen_width * 0.9, screen_height * 0.75
    );
	board_rect.x = (screen_width - board_rect.w) / 2;
	board_rect.y = (screen_height * 0.85 - board_rect.h) / 2;
	
    SDL_RenderCopy(renderer, board_drawer.get_texture().get(), NULL, &board_rect);
    
    SDL_Rect player_rect;
    rescale(
        (player_rect.w = 100), (player_rect.h = 55),
        screen_width, screen_height * 0.04
    );
    int score_y = screen_height * 0.93;
    int name_y = screen_height * 0.97;
    int name_dy = screen_height * 0.04;
    int team_width = screen_width * 0.7 / teams.size();
    
    for(int team = 0; team < teams.size(); team++){
        int score_x = (team + 0.5) * screen_width / teams.size();
        
        if(scores[team] == nullptr || view->get_scores()[team] != last_scores[team]){
            scores[team] = make_unique<Msg>(to_string(view->get_scores()[team]), text_color, *score_font, renderer);
        }
        scores[team]->render_centered(score_x, score_y, Alignment::CENTER);

        if(team_names.size() > 0) team_names[team].render_centered(score_x, name_y, Alignment::CENTER);

        for(int i = 0; i < teams[team].size(); i++){
            double x = (1 + 2. * i - teams[team].size()) / (2. * teams[team].size());
            player_rect.x = score_x + team_width * x;
            player_rect.y = score_y - screen_height * 0.1 * (1 - 3*x*x);
            if(names[team].size() > 0){
                names[team][i].render_centered(player_rect.x, player_rect.y + name_dy, Alignment::CENTER);
            }
            
            player_rect.x -= player_rect.w / 2;
            player_rect.y -= player_rect.h / 2;
            
            SDL_RenderCopy(
                renderer,
                board_drawer.get_tank_image(teams[team][i]).icon.get(),
                NULL, &player_rect
            );
        }
    }
}

void GameDrawer::step(){
    board_drawer.step();
}