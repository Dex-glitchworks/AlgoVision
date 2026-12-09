#include<iostream>
#include<vector>
#include"raylib.h"
#include<string>

using namespace std;

int j =0;
const int Screen_width = 1200;
const int Screen_height = 800;
vector<float>targetX;
vector<float>Xcoord;
const float speed = 200.0f;
const float x_offset = 350.0f;

struct GraphConfig{
    int base_Y = 750;
    int scale = 5;
    int spacing = 5;
    int Bar_width = 20;
    Color barcolor = BLUE; // This isn't a data type in c++ but in raylib this is defined as a data type using struct.
};

void DrawCodePanel(){
    DrawLine(345, 0, 345, Screen_height, WHITE);
    DrawText("Code Panel", 20, 140, 30, GREEN);
    DrawText("Sorting Algorithm: Bubble Sort", 20, 200, 20, WHITE);
    DrawText("Time Complexity: O(n^2)", 20, 230, 20, WHITE);
    DrawText("Space Complexity: O(1)", 20, 260, 20, WHITE);
}


class BarVisualizer{
    GraphConfig config;
    public:
    BarVisualizer(GraphConfig setting){
            config = setting;
    } 
    void DrawBar(const vector<int>& arr,vector<float>&Xcoord) //const vector<int>& arr is used to avoid copying the array and to ensure that the function does not modify the original array//
        {
        for(int k = 0; k < arr.size(); k++) {
            float x = Xcoord[k];
            int height = arr[k] * config.scale;
            int y = config.base_Y - height;
            string value = to_string(arr[k]);
            if(k == j ){
                DrawRectangle(
                    x, y,
                    config.Bar_width,
                    height,
                    RED
                );
                    DrawText(
                    value.c_str(),
                    Xcoord[k],
                    config.base_Y + 10,
                    10,
                    WHITE
                    );
            }
            else if( k == j+1){
                DrawRectangle(
                    x, y,
                    config.Bar_width,
                    height,
                    YELLOW
                );
                DrawText(
                    value.c_str(),
                    Xcoord[k],
                    config.base_Y + 10,
                    10,
                    WHITE
                 );
            }
            else{
                DrawRectangle(
                    x, y,
                    config.Bar_width,
                    height,
                    config.barcolor
                );
                
                DrawText(
                    value.c_str(),
                    Xcoord[k],
                    config.base_Y + 10,
                    10,
                    WHITE
                );
            }
    }
    }
};

int main(){
    int i = 0;
    float time = GetFrameTime();
    float movement = speed * time;
    float timer = 0.0f;
    float delay = 0.75f;
    bool sorting = true;
    int num,temp;
    GraphConfig settings;
    BarVisualizer visualizer(settings);
    vector<int>arr;

    cout<<"enter the elements for your array:"<<"\n";
    for(int i = 0 ; i < 10 ; i++){
        cin>>num;
        arr.push_back(num);
    }
    for (int k = 0; k < arr.size(); k++) {
        float x = x_offset + k * (settings.Bar_width + settings.spacing);

        Xcoord.push_back(x);
        targetX.push_back(x);
    }
    for(int k =0 ;k<arr.size();k++){
        if(Xcoord[k]  < targetX[k]){
            Xcoord[k] += movement;

            if(Xcoord[k] > targetX[k]){
                Xcoord[k] = targetX[k];
            }
        }
        else if(Xcoord[k] > targetX[k]){
            Xcoord[k] -= movement;

            if(Xcoord[k] < targetX[k]){
                Xcoord[k] = targetX[k];
            }
        }
    }
    InitWindow(Screen_width,Screen_height,"Data_Visualizer");
    SetTargetFPS(60);

    while(!WindowShouldClose()){
        timer += GetFrameTime();
        if(timer >= delay && sorting){
            if(j<arr.size()-1){
                if(arr[j] > arr[j+1]){
                    temp = arr[j];
                    arr[j] = arr[j+1];
                    arr[j+1] = temp;
                }
                j++;
            }
            else{
                j=0;
                i++;
            }
            if(i >= arr.size()-1){
                sorting = false;
            }
            timer = 0.0f;
        }


    //Drawing//
    BeginDrawing();
    ClearBackground(BLACK);
    DrawCodePanel();
    visualizer.DrawBar(arr, Xcoord);
    DrawText("AlgoVision", 500, 20, 30, WHITE);
    if (!sorting) {
        DrawText("Sorting Complete!", 450, 100, 30, GREEN);
    }
    EndDrawing();
    }
    CloseWindow();
    return 0;
}