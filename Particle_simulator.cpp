#include <iostream>
#include <vector>
#include <random>
#include <ctime>
#include <thread>
#include <chrono>

struct vec2 {
    float x = 0.0;
    float y = 0.0;
};
struct lt{  
    float hp = 0.0;
};

class particle_system{

    private:
    std::vector<vec2> velocity;
    std::vector<vec2> positions;
    std::vector<lt> life_time;
    vec2 gravity;
    const int WIDTH = 20;
    const int HEIGHT = 10;
    float dt = 0.032;

    public:
    void part_ini(size_t num){
        srand(time(NULL));
        gravity.x = 0.0;
        gravity.y = -9.8;
        velocity.resize(num);
        positions.resize(num); 
        life_time.resize(num);
        
        for(int i = 0; i < num ; i++){
            //std::cout << "vector created\n";
            vec2 v;
            vec2 p;
            lt l;
            p.x = 0.0f;
            p.y = 0.0f;
            l.hp = 2.0f + (rand() % 300)/100.0f;
            v.x = -5.0f + (rand() % 1000) / 100.0f;
            v.y = 5.0f + (rand() % 500) / 100.0f; 
            velocity[i] = v;
            positions[i] = p;
            life_time[i] = l; 
        }
    }               

    void velocity_update(){
        
        for(int i  = 0; i < velocity.size() ; i++){
            velocity[i].x += gravity.x * dt;
            velocity[i].y += gravity.y * dt; 
            //std::cout << "updated\n";
        }

    }

    void positions_update(){

        for(int i  = 0; i < positions.size() ; i++){
            positions[i].x += velocity[i].x * dt;
            positions[i].y += velocity[i].y * dt; 
            //std::cout << "updated\n";
        }

    }

    void life_time_check(){
        for(int i = 0; i < life_time.size();){
            
            life_time[i].hp -= dt;
            if(life_time[i].hp <= 0)
            {
                std::swap(life_time[i],life_time.back());
                std::swap(velocity[i],velocity.back());
                std::swap(positions[i],positions.back());
                //std::cout << "PARTICLE DEAD\n";
                life_time.pop_back();
                velocity.pop_back();
                positions.pop_back();
                part_respawn();
                //std::cout << "respawned\n";
            }
            else{
                ++i;
            }
           
        }
    }

    void part_respawn(){
        vec2 v;
        vec2 p; 
        lt l;
        p.x = 0.0f; 
        p.y = 0.0f;
        l.hp = 2.0f + (rand() % 300)/100.0f;
        v.x = -5.0f + (rand() % 1000) / 100.0f;
        v.y = 5.0f + (rand() % 500) / 100.0f;
        life_time.push_back(l);
        velocity.push_back(v);
        positions.push_back(p);
    }


    void particles_update(){
        bool running = true;
        while(running)
        {
            life_time_check();    
            velocity_update();
            positions_update();
            draw();
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }

    }
    
    void draw(){
        std::cout << "\033[2J\033[H";
        char grid[HEIGHT][WIDTH];
        for(int y = 0; y < HEIGHT; y++)
            for(int x = 0; x < WIDTH; x++)
                grid[y][x] = ' ';
        
        
        for(size_t i = 0; i < positions.size(); i++){
            int col = (int)(positions[i].x + WIDTH/2);
            int row = (int)(positions[i].y + HEIGHT/2);
            if(col >= 0 && col < WIDTH && row >= 0 && row < HEIGHT){
                grid[row][col] = '|';
            }
        }
        
        
        for(int y = 0; y < HEIGHT; y++){
            for(int x = 0; x < WIDTH; x++)
                std::cout << grid[y][x];
            std::cout << '\n';
        }
    }


};

int main(){
particle_system p;
p.part_ini(50);
p.particles_update();
}