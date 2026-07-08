#include <iostream>
#include <cmath>
#include <stack>
#include <chrono>
#include <vector>

#define WIDTH 7
#define HEIGHT 6
#define DEPTH 6
int depth = DEPTH ;

using namespace std;
using namespace std::chrono;

class Board {
    public :
        vector<vector<char> > board;
        int top[WIDTH];

    Board() : board(WIDTH, vector<char>(HEIGHT, '_')) {
        for (int i = 0; i < WIDTH; ++i) {
            top[i] = 0;
        }
    }
        

};
void PrintBoard(Board &game);
int MakeMove(Board &game, int playedMove, char player);
int CheckWin(Board &game, int playedMove, char player);
void ChangePlayer(char *player);
int ForcedMove(Board &game, char player);
int IsWinning(Board &game, char player);
double Eval(Board &game, char player);
void BestMove(Board &game, char player);


int main(){
    Board gameboard;
    int playedMove;
    char player = 'X';
    double eval;
    int movecount = 0;
    int duration;

    eval = Eval(gameboard,'O');
        cout<<"Eval : "<<eval<<endl;
        BestMove(gameboard,'O');
        PrintBoard(gameboard);

    while(1){
        cin>>playedMove;
        auto start = high_resolution_clock::now();
        if(playedMove == -1) break;

        
        if(!MakeMove(gameboard, playedMove, player)){
            continue;
        }
        if(CheckWin(gameboard, playedMove, player)){
                PrintBoard(gameboard); 
                cout<<player<<" Wins"<<endl;
                break;
        }
        eval = Eval(gameboard,player);
        cout<<"Eval : "<<eval<<endl;
        BestMove(gameboard,player);
        PrintBoard(gameboard);
        ChangePlayer(&player);
        movecount++;

      

         auto stop = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(stop - start);
        auto duration_ms = duration_cast<milliseconds>(stop - start).count();

        // if(duration_ms < 1000){
        //     depth ++;
        // }
    //    cout << "Time taken by function "<< duration.count()/1000 << " miliseconds" << endl;
    }

}

int CheckWin(Board &game, int playedMove, char player){
    int counter = 1, position = 1,move = playedMove-1;

//HORIZONTAL
    while( (move - position) >= 0  &&  game.board[move - position][game.top[move]-1] == player ){
        position++; counter++;
    } position = 1;

    while( (move + position) < WIDTH  &&  game.board[move + position][game.top[move]-1] == player ){
        position++; counter++;
    } position = 1;

    if(counter > 3 ) {return 1;}
    counter = 1;
//VERTICAL
    while( (game.top[move] - position-1) >= 0  &&  game.board[move][game.top[move] - position-1] == player){
        counter++;
        position++;
    } position = 1;

    while( (game.top[move] + position-1) < HEIGHT  &&  game.board[move][game.top[move] + position-1] == player){
        position++; counter++;
    } position = 1;
    
    if(counter > 3 ) {return 1;}
    counter = 1;
//DIAGONALS1
    while ( (move - position) >= 0  && (game.top[move] - position-1) >= 0  &&  game.board[move - position][game.top[move] - position-1] == player ){
        position++; counter++;
    } position = 1;

    while ( (move + position) < WIDTH  && (game.top[move] + position-1) < HEIGHT  &&  game.board[move + position][game.top[move] + position-1] == player ){
        position++; counter++;
    } position = 1; 
    
  if(counter > 3 ) {return 1;}
    counter = 1;
//DIAGONALS1
    while ( (move - position) >= 0  && (game.top[move] + position-1) < HEIGHT  &&  game.board[move - position][game.top[move] + position-1] == player ){
        position++; counter++;
    } position = 1;

    while ( (move + position) < WIDTH  && (game.top[move] - position-1) >= 0  &&  game.board[move + position][game.top[move] - position-1] == player ){
        position++; counter++;
    } position = 1;

   if(counter > 3 ) {return 1;}
    counter = 1;

    return 0;


}
int MakeMove(Board &game, int playedMove, char player){
    if(playedMove < 1 || playedMove > WIDTH || game.top[playedMove-1] >= HEIGHT){
        
        return 0;
    }
    int move = playedMove - 1;

    game.board[move][game.top[move]] = player; 
    game.top[move]++;

    return 1;
}
void PrintBoard(Board &game){
    for(int j=HEIGHT-1; j>=0; j--){
        for(int i=0 ; i<WIDTH ; i++){
            cout<<game.board[i][j]<<' ';
        }
        cout<<endl;
    }
}
void ChangePlayer(char *player){
     *player = (*player == 'X') ? 'O' : 'X';
}
void RemoveMove(Board &game, int removeMove){
    game.top[removeMove -1]--;
    game.board[removeMove-1][game.top[removeMove -1]] = '_';
}

int IsWinning(Board &game, char player){
    ChangePlayer(&player);
    for(int i = 1; i <= WIDTH; i++){
        if(MakeMove(game,i,player)){
            if(CheckWin(game,i,player)==1){
                RemoveMove(game,i);
                return i;
            }
            RemoveMove(game,i);
        }
    }
    return 0;
}

int ForcedMove(Board &game, char player){

    for(int i = 1; i <= WIDTH; i++){
        if(MakeMove(game,i,player)){
            if(CheckWin(game,i,player)==1){
                RemoveMove(game,i);
                return i;
            }
            RemoveMove(game,i);
        }
    }
    return 0;
}

void UpdateScore(long long int *points,char player,int depth){
    if(player == 'X'){
        points[0] += pow(WIDTH,depth); 
    }else{
        points[1] += pow(WIDTH,depth);
    }
}

void Calculation(Board &game, char player,long long int *points,int depth){
    if(depth < 1){
        points[2]++;
        return;
    }

    int isWinning = IsWinning(game, player);
    int forcedM = ForcedMove(game, player);
    

    ChangePlayer(&player);

    if(isWinning){
       // cout<<"Winning ";
        // PrintBoard(game);
        UpdateScore(points,player,depth);
        return;
    }
    if(forcedM){
        //cout<<"fM "<<depth;
        MakeMove(game,forcedM,player);
        Calculation(game,player,points,depth);
        RemoveMove(game,forcedM);
        return;
    }
    for(int i=1; i<= WIDTH; i++){
        if(MakeMove(game,i,player)){
            Calculation(game,player,points,depth-1);
            RemoveMove(game,i);
        }
    }
}

double Eval(Board &game, char player){
    long long int points[3]= {0,0,0};
    long long int sum;
    double eval;
    //int depth = DEPTH;

    Calculation(game,player,points,depth);

    sum = points[0]+points[1]+ points[2];
    eval = ((points[0]-points[1])*10.0/sum);
    //cout<<points[0]<<' '<<points[1]<<' '<<points[2]<<' '<<endl;
    // cout<<eval<<endl;

    return eval;
    
}

void BestMove(Board &game, char player){
    

    int winningMove = IsWinning(game,player);
    if(winningMove){
        int bestmove = winningMove;
        cout<<"Winning Move : "<<bestmove<<endl;
    }
    else{
        ChangePlayer(&player);
        double maxeval=-10.0,mineval=10.0,eval;
        int maxmove= -1,minmove= -1;

    for(int i=1; i<=WIDTH; i++){
        if(MakeMove(game,i,player)){

            eval = Eval(game,player);
            if(maxeval< eval){
                maxeval = eval;
                maxmove = i;
            }
            if(mineval>eval){ 
                mineval = eval;
                minmove = i;
            } 
            RemoveMove(game,i);
        }
    }
    if(player == 'X'){
        cout<<"Best Move : "<<maxmove<<endl;
        cout<<"Worst Move : "<<minmove<<endl;
    }else if(player == 'O'){
        cout<<"Best Move : "<<minmove<<endl;
        cout<<"Wrost Move : "<<maxmove<<endl;
    }
}

}