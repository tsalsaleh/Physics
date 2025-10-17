//I am using the Raylib library for visualization of my physics.

#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <math.h>
#define FPS 60
#define WIDTH 1920
#define HEIGHT 1080
//this will change how much acceleration a key press will give
#define KEY_ACCELERATION 0.005
#define MAX_SPEED 50
#define MAX_ACCELERATION 0.5

#define FRICTION 0

//After a bounce how much velocity it will have compared to before
#define BOUNCE_DECAY 1

//The decay rate of acceleration while not touching any buttons
#define DECAY_RATE 0
//struct for position
typedef struct position{
    double x;
    double y;
}position;
//struct for velocity
typedef struct velocity{
    double x;
    double y;
}velocity;
//struct for acceleration
typedef struct acceleration{
    double x;
    double y;
}acceleration;

//this struct is an object that has all the physics that we work with
typedef struct object{
    position position;
    velocity velocity;
    acceleration acceleration;
}Object;
//struct for a node of a linked list which contains the object
typedef struct Node{
    int id;
    Object * obj;
    struct Node * next;
}Node;
//struct for a simple linked list
typedef struct LinkedList{
    int id;
    Node * head;
    Node * tail;
}LL;

//This function will initialize all the values to 0, so there is nothing wonky going on.
Object *makeObject(){
    Object * obj = malloc(sizeof(Object));
    obj->position.x = 0;
    obj->position.y = 0;

    obj->velocity.x = 0;
    obj->velocity.y = 0;

    obj->acceleration.x = 0;
    obj->acceleration.y = 0;

    return obj;
}
//given an object it will update its position and velocity depedening on the FPS
void updateObject(Object * obj){
    obj->position.x += obj->velocity.x;
    obj->position.y += obj->velocity.y;

    obj->velocity.x += obj->acceleration.x;
    obj->velocity.y += obj->acceleration.y;

    //now add friction, it opposes acceleration
    if(obj->velocity.x>0){
        obj->velocity.x += -FRICTION;
    }else{
        obj->velocity.x += FRICTION;
    }
        //now add friction, it opposes acceleration
    if(obj->velocity.y>0){
        obj->velocity.y += -FRICTION;
    }else{
        obj->velocity.y += FRICTION;
    }

    //incase of overshooting
    if(obj->position.x > WIDTH){
        obj->position.x = WIDTH;
        obj->velocity.x = -obj->velocity.x * BOUNCE_DECAY;
        obj->acceleration.x = 0;
    }
    if(obj->position.x < 0){
        obj->position.x = 0;
        obj->velocity.x = -obj->velocity.x * BOUNCE_DECAY;
        obj->acceleration.x = 0;
    }
    if(obj->position.y > HEIGHT){
        obj->position.y = HEIGHT;
        obj->velocity.y = -obj->velocity.y * BOUNCE_DECAY;
        obj->acceleration.y = 0;
    }
    if(obj->position.y < 0){
        obj->position.y = 0;
        obj->velocity.y = -obj->velocity.y * BOUNCE_DECAY;
        obj->acceleration.y = 0;
    }
    //checking max speed and acceleration
    if(obj->velocity.x > MAX_SPEED)obj->velocity.x = MAX_SPEED;
    else if(obj->velocity.x < -MAX_SPEED)obj->velocity.x = -MAX_SPEED;
    if(obj->velocity.y > MAX_SPEED)obj->velocity.y = MAX_SPEED;
    else if(obj->velocity.y < -MAX_SPEED)obj->velocity.y = -MAX_SPEED;

    if(obj->acceleration.x > MAX_ACCELERATION)obj->acceleration.x = MAX_ACCELERATION;
    else if(obj->acceleration.x < -MAX_ACCELERATION)obj->acceleration.x = -MAX_ACCELERATION;
    if(obj->acceleration.y > MAX_ACCELERATION)obj->acceleration.y = MAX_ACCELERATION;
    else if(obj->acceleration.y < -MAX_ACCELERATION)obj->acceleration.y = -MAX_ACCELERATION;
    
}
//For every object they will update their positioning and velocity
void move(LL * list){
    Node * current = list->head;
    while(current != NULL){
        updateObject(current->obj);
        current = current->next;
    }
}

void drawObject(Object * obj){
    BeginDrawing();
    ClearBackground(BLACK);
    DrawCircle(obj->position.x,obj->position.y,10,GREEN);
    EndDrawing();
}
int main(){
    //this will be the main physics object that will be moving around
    Object * main = makeObject();
    Node * mainNode = malloc(sizeof(Node));
    mainNode->obj = main;
    mainNode->next = NULL;
    LL * objList = malloc(sizeof(LL));

    objList->head = objList->tail = mainNode;

    InitWindow(WIDTH,HEIGHT,"TESTER PHYSISICS");
    SetTargetFPS(FPS);
    char buffer[100];

    while(!WindowShouldClose()){
        move(objList);
        sprintf(buffer,"Velocity: x:%f, y:%f\nAcceleration: x:%f, y:%f",main->velocity.x,main->velocity.y,main->acceleration.x,main->acceleration.y);
        DrawText(buffer,0,0,17,WHITE);
        if(IsKeyDown(KEY_DOWN)){
            //We add y because the origin of the position system is at the top left
            main->acceleration.y += KEY_ACCELERATION;
        }else if(IsKeyDown(KEY_RIGHT)){
            main->acceleration.x += KEY_ACCELERATION;
        }else if(IsKeyDown(KEY_LEFT)){
            main->acceleration.x += -KEY_ACCELERATION;
        }else if(IsKeyDown(KEY_UP)){
            main->acceleration.y += -KEY_ACCELERATION;
        }else{
            main->acceleration.x *= DECAY_RATE;
            main->acceleration.y *= DECAY_RATE;
        }
        move(objList);
        drawObject(main);
    }
    CloseWindow();

}