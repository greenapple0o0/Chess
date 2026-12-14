#include<iostream>
#include <cctype>
#include <cmath>
#include<SFML/Graphics.hpp>
#include <stdexcept>
#include<string.h>
#include<random>
struct moves
{
    char p;
    int from_x;
    int from_y;
    int to_x;
    int to_y;  
    char q;
    char turn;
};
struct notations_struct{
    std::string syntax;
    char turn;
};

class board{
    std::vector<moves> all_moves;
    std::vector<moves> stored_moves;
    std::vector<notations_struct> notations;
    private:
        bool undot;
        bool undo;
        char piece[8][8]={
            {'r','p','.','.','.','.','P','R'},
            {'n','p','.','.','.','.','P','N'},
            {'b','p','.','.','.','.','P','B'},
            {'q','p','.','.','.','.','P','Q'},
            {'k','p','.','.','.','.','P','K'},
            {'b','p','.','.','.','.','P','B'},
            {'n','p','.','.','.','.','P','N'},
            {'r','p','.','.','.','.','P','R'}
         
        };
        char default_postion[8][8]={
            {'r','p','.','.','.','.','P','R'},
            {'n','p','.','.','.','.','P','N'},
            {'b','p','.','.','.','.','P','B'},
            {'q','p','.','.','.','.','P','Q'},
            {'k','p','.','.','.','.','P','K'},
            {'b','p','.','.','.','.','P','B'},
            {'n','p','.','.','.','.','P','N'},
            {'r','p','.','.','.','.','P','R'}
         
        };
        bool wking_unmoved;
        bool bking_unmoved;
        int kx,ky;
        int KX,KY;
        char turn = 'w';
        int selected_x =-1;
        int selected_y=-1;
        sf::Texture bking,bpawn,bknight,bbishop,bqueen,brook,wking,wpawn,wknight,wbishop,wqueen,wrook;
        sf::Sprite bking_sprite,bpawn_sprite,bknight_sprite,bbishop_sprite,bqueen_sprite,brook_sprite,wking_sprite,wpawn_sprite,wknight_sprite,wbishop_sprite,wqueen_sprite,wrook_sprite;
        sf::Font font;
        float cellsizex,cellsizey;
        sf::RectangleShape square;
        sf::RectangleShape button1;
        sf::RectangleShape button2;
        sf::RectangleShape button3;
        sf::RectangleShape button4;


        sf::RectangleShape border;
        float height;
        float width;    
        bool promote=false;    
        char promoter;

          public:
        board(sf::RenderWindow &window,int heigh,int widt):
        font("../chess-engine/img/roboto.ttf"),
        bking("../chess-engine/img/Black_Pieces/Black_King.png.png"),
        bpawn("../chess-engine/img/Black_Pieces/Black_Pawn.png.png"),
        bknight("../chess-engine/img/Black_Pieces/Black_Knight.png.png"),
        bbishop("../chess-engine/img/Black_Pieces/Black_Bishop.png.png"),
        bqueen("../chess-engine/img/Black_Pieces/Black_Queen.png.png"),
        brook("../chess-engine/img/Black_Pieces/Black_Rook.png.png"),
        wking("../chess-engine/img/White_Pieces/White_King.png.png"),
        wpawn("../chess-engine/img/White_Pieces/White_Pawn.png.png"),
        wknight("../chess-engine/img/White_Pieces/White_Knight.png.png"),
        wbishop("../chess-engine/img/White_Pieces/White_Bishop.png.png"),
        wqueen("../chess-engine/img/White_Pieces/White_Queen.png.png"),
        wrook("../chess-engine/img/White_Pieces/White_Rook.png.png"),
        bking_sprite(bking),
        bpawn_sprite(bpawn),
        bknight_sprite(bknight),
        bbishop_sprite(bbishop),       
        bqueen_sprite(bqueen),
        brook_sprite(brook),
        wking_sprite(wking),
        wpawn_sprite(wpawn),
        wknight_sprite(wknight),
        wbishop_sprite(wbishop),
        wqueen_sprite(wqueen),
        wrook_sprite(wrook)



        
        
        {
            wking_unmoved=true;
            bking_unmoved=true;
            undo=false;
            height= heigh;
            width =widt;
            cellsizex=width/8.0f;
            cellsizey=height/8.0f;
            border.setSize({2,height+25});
            border.setPosition({width+25,0});
            border.setFillColor(sf::Color(225, 225, 225));



  
        bking_sprite.setScale({cellsizex/bking.getSize().x,cellsizey/bking.getSize().y});
        bbishop_sprite.setScale({cellsizex/bbishop.getSize().x,cellsizey/bbishop.getSize().y});
        bknight_sprite.setScale({cellsizex/bknight.getSize().x,cellsizey/bknight.getSize().y});
        bqueen_sprite.setScale({cellsizex/bqueen.getSize().x,cellsizey/bqueen.getSize().y});
        brook_sprite.setScale({cellsizex/brook.getSize().x,cellsizey/brook.getSize().y});
        bpawn_sprite.setScale({cellsizex/bpawn.getSize().x,cellsizey/bpawn.getSize().y});
        wking_sprite.setScale({cellsizex/wking.getSize().x,cellsizey/wking.getSize().y});
        wpawn_sprite.setScale({cellsizex/wpawn.getSize().x,cellsizey/wpawn.getSize().y});
        wknight_sprite.setScale({cellsizex/wknight.getSize().x,cellsizey/wknight.getSize().y});
        wbishop_sprite.setScale({cellsizex/wbishop.getSize().x,cellsizey/wbishop.getSize().y}); 
        wqueen_sprite.setScale({cellsizex/wqueen.getSize().x,cellsizey/wqueen.getSize().y});
        wrook_sprite.setScale({cellsizex/wrook.getSize().x,cellsizey/wrook.getSize().y});
        

             };
        
        char getpiece(int x, int y){
           
            return piece[x][y];
        }
        void setpiece(int initx,int inity, int x, int y, char p,char turn){
            char q = piece[x][y];
            piece[x][y]=p;
            selected_x=-1;
            selected_y=-1;
            piece[initx][inity]='.';
            if(!undo){
                if(p=='k'){
                    wking_unmoved=false;
                    if(initx-x==2){
                        piece[3][0]='r';
                        piece[0][0]='.';
                    }else if(initx-x==-2){
                        piece[5][0]='r';
                        piece[7][0]='.';
                    }
                
                }else if(p=='K'){
                    bking_unmoved=false;
                    if(initx-x==2){
                        piece[3][7]='R';
                        piece[0][7]='.';
                    }else if(initx-x==-2){
                        piece[5][7]='R';
                        piece[7][7]='.';
                    }
                }

                undo=false;
                stored_moves.push_back({p,initx,inity,x,y,q,turn});

            }else if(undo){
                auto sm= stored_moves.back();
                    if(sm.p=='k'){
                    if(sm.from_x-sm.to_x==2){
                        wking_unmoved=true;
                        piece[3][0]='.';
                        piece[0][0]='r';
                    }else if(sm.from_x-sm.to_x==-2){
                        wking_unmoved=true;
                        piece[5][0]='.';
                        piece[7][0]='r';
                    }
                
                }else if(sm.p=='K'){
                    if(sm.from_x-sm.to_x==2){
                        bking_unmoved=true;
                        piece[3][7]='.';
                        piece[0][7]='R';
                    }else if(sm.from_x-sm.to_x==-2){
                        bking_unmoved=true;

                        piece[5][7]='.';
                        piece[7][7]='R';
                    }
                    undo=false;
                }
            }
        }
        void unselect(){
            selected_x=-1;
            selected_y=-1;
            undot=true;
        }
        void select(int x,int y){
            selected_x=x;
            selected_y=y;
        }
        float getcellsizex(){
            return cellsizex;
        }
        float getcellsizey(){
            return cellsizey;
        }
        void draw(sf::RenderWindow &window){
            square.setSize({cellsizex,cellsizey});
            for(int i=0;i<8;i++){
                for(int j=0;j<8;j++){
                    if(i==selected_x && j == selected_y){
                        square.setFillColor(sf::Color::Blue);
                    }
                    else if ((i+j) % 2 ==0){
                        square.setFillColor(sf::Color::Black);
                    }else{
                        square.setFillColor(sf::Color::White);
                    }
                    square.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(square);

                }
            }
            


            }
        void print_piece(){
            for(int i=0;i<8;i++){
                for(int j=0; j<8;j++){
                    std::cout<< piece[i][j]<< "\t";
                }
                std::cout<< std::endl;
            }
        }
        void get_king(){
             for(int i=0;i<8;i++){
                for(int j=0; j<8;j++){
                    if(piece[i][j]=='k'){
                        kx=i;
                        ky=j;
                    }
                    if(piece[i][j]=='K'){
                        KX=i;
                        KY=j;
                    }
                }
            }

        }
        void undoter(bool x){
            undot=x;
        }
        
    void promotion_box(sf::RenderWindow &window){
           if(promote){
             sf::RectangleShape promotionbox;
            promotionbox.setFillColor(sf::Color((20, 184, 166)));
            promotionbox.setSize({cellsizex*4,cellsizey});
            promotionbox.setPosition({(width - promotionbox.getSize().x )/2.0f  ,(height- promotionbox.getSize().y)/2.0f});
            window.draw(promotionbox);

            if(promoter=='p'){

                    wbishop_sprite.setPosition({promotionbox.getPosition().x  , promotionbox.getPosition().y} );
                    wknight_sprite.setPosition({promotionbox.getPosition().x+ cellsizex  , promotionbox.getPosition().y} );
                    wrook_sprite.setPosition({promotionbox.getPosition().x + cellsizex*2  , promotionbox.getPosition().y} );
                    wqueen_sprite.setPosition({promotionbox.getPosition().x +cellsizex*3 , promotionbox.getPosition().y} );
                    window.draw(wbishop_sprite);
                    window.draw(wknight_sprite);
                    window.draw(wrook_sprite);
                    window.draw(wqueen_sprite);
                    


        
            }    else if (promoter=='P')
            {
                    bbishop_sprite.setPosition({promotionbox.getPosition().x  , promotionbox.getPosition().y} );
                    bknight_sprite.setPosition({promotionbox.getPosition().x+cellsizex  , promotionbox.getPosition().y} );
                    brook_sprite.setPosition({promotionbox.getPosition().x +cellsizex*2  , promotionbox.getPosition().y} );
                    bqueen_sprite.setPosition({promotionbox.getPosition().x +cellsizex*3 , promotionbox.getPosition().y} );
                    window.draw(bbishop_sprite);
                    window.draw(bknight_sprite);
                    window.draw(brook_sprite);
                    window.draw(bqueen_sprite);
                
            }


           }
        
        }
        void pawn_promotion(int x, int y, int which_piece,char turn){
            promote =false;
            char promo;
            if (turn =='w'){
                  switch (which_piece)
            {
                case 2:
                    promo='b';
                    break;
                case 3:
                    promo ='n';
                    break;

                case 4:
                    promo = 'r';
                    break;

                case 5:
                    promo = 'q';
                    break;
                default:
                  break;
                
                
                }  
            }
            else{
                switch (which_piece)
            {
                case 2:
                    promo='B';
                    break;
                case 3:
                    promo ='K';
                    break;
                case 4:
                    promo = 'R';
                    break;
                case 5:
                    promo = 'Q';
                    break;
                default:
                    break;
                
                
                }  

            }
            piece[x][y]=promo;

        }
        bool is_valid_pawn_move(int init_x,int init_y,int final_x,int final_y,char p){
            if(p=='p'){
                if(init_x==final_x && init_y+1==final_y && piece[final_x][final_y]=='.'){
                  
                    return true;
                }
                else if(init_y==1 && init_x==final_x && init_y+2==final_y && piece[final_x][final_y]=='.' && piece[final_x][final_y-1]=='.' ){
                    
                    return true;
                }
                else if(init_x+1==final_x && init_y+1==final_y && !(std::islower(piece[final_x][final_y])) && piece[final_x][final_y]!='.'){
                    return true;
                }
                else if(init_x-1==final_x && init_y+1==final_y && !(std::islower(piece[final_x][final_y])) &&piece[final_x][final_y]!='.' ){
                    return true;
                }
                

            }
            if(p=='P'){
                if(init_x==final_x && init_y-1==final_y && piece[final_x][final_y]=='.' ){
                    return true;
                }
                else if(init_y==6 && init_x==final_x && init_y-2==final_y && piece[final_x][final_y]=='.' && piece[final_x][final_y+1]=='.' ){
                    return true;
                }
                else if(init_x+1==final_x && init_y-1==final_y && !std::isupper(piece[final_x][final_y]) && piece[final_x][final_y]!='.' ){
                    return true;
                }
                else if(init_x-1==final_x && init_y-1==final_y && !std::isupper(piece[final_x][final_y]) && piece[final_x][final_y]!='.' ){
                    return true;
                }



            }
            
            return false;
        }
        bool can_promote(int final_y,char p){
            if(( p== 'p' && final_y==7) || (p == 'P' && final_y==0)){
                promote=true;
                promoter=p;
            return true;
           
        }
        return false;
    }

    
        bool is_valid_rook_move(int init_x,int init_y,int final_x,int final_y,char p){
            if(p=='r'){
                if(init_x==final_x && init_y!=final_y){
                    int step = (final_y>init_y)?1:-1;
                    for(int i=init_y+step;i!=final_y;i+=step){
                        if(piece[init_x][i]!='.'){
                            return false;
                        }
                    }
                    if(piece[final_x][final_y]=='.' || !std::islower(piece[final_x][final_y])){
                        return true;
                    }
                }
                else if(init_y==final_y && init_x!=final_x){
                    int step = (final_x>init_x)?1:-1;
                    for(int i=init_x+step;i!=final_x;i+=step){
                        if(piece[i][init_y]!='.'){
                            return false;
                        }
                    }
                    if(piece[final_x][final_y]=='.' || !std::islower(piece[final_x][final_y])){
                        return true;
                    }

                }

            }
            if(p=='R'){
                if(init_x==final_x && init_y!=final_y){
                    int step = (final_y>init_y)?1:-1;
                    for(int i=init_y+step;i!=final_y;i+=step){
                        if(piece[init_x][i]!='.'){
                            return false;
                        }
                    }
                    if(piece[final_x][final_y]=='.' || !std::isupper(piece[final_x][final_y])){
                        return true;
                    }
                }
                else if(init_y==final_y && init_x!=final_x){
                    int step = (final_x>init_x)?1:-1;
                    for(int i=init_x+step;i!=final_x;i+=step){
                        if(piece[i][init_y]!='.'){
                            return false;
                        }
                    }
                    if(piece[final_x][final_y]=='.' || !std::isupper(piece[final_x][final_y])){
                        return true;
                    }
                }

            }

          
            return false;

        }
        bool is_valid_knight_move(int init_x,int init_y,int final_x,int final_y,char p){
            if(p=='n'){
                if((std::abs(init_x-final_x)==2 && std::abs(init_y-final_y)==1) || (std::abs(init_x-final_x)==1 && std::abs(init_y-final_y)==2)){
                    if(piece[final_x][final_y]=='.' || !std::islower(piece[final_x][final_y])){
                        return true;
                    }
                }
            }
            if(p=='N'){
                if((std::abs(init_x-final_x)==2 && std::abs(init_y-final_y)==1) || (std::abs(init_x-final_x)==1 && std::abs(init_y-final_y)==2)){
                    if(piece[final_x][final_y]=='.' || !std::isupper(piece[final_x][final_y])){
                        return true;
                    }
                }
            }
            return false;
        }
        bool is_valid_bishop_move(int init_x,int init_y,int final_x,int final_y,char p){
            if(p=='b'){
                if(std::abs(init_x-final_x)==std::abs(init_y-final_y)){
                    int step_x = (final_x>init_x)?1:-1;
                    int step_y = (final_y>init_y)?1:-1;
                    int x=init_x+step_x;
                    int y=init_y+step_y;
                    while(x!=final_x && y!=final_y){
                        
                        if(piece[x][y]!='.'){
                            return false;
                        }
                        
                        x+=step_x;
                        y+=step_y;
                    }
                    if(piece[final_x][final_y]=='.' || !std::islower(piece[final_x][final_y])){
                        return true;
                    }
                }
            }
            if(p=='B'){
                if(std::abs(init_x-final_x)==std::abs(init_y-final_y)){
                    int step_x = (final_x>init_x)?1:-1;
                    int step_y = (final_y>init_y)?1:-1;
                    int x=init_x+step_x;
                    int y=init_y+step_y;
                    while(x!=final_x && y!=final_y){
                        if(piece[x][y]!='.'){
                            return false;
                        }
                        x+=step_x;
                        y+=step_y;
                    }
                    if(piece[final_x][final_y]=='.' || !std::isupper(piece[final_x][final_y])){
                        return true;
                    }
                }
            }
            return false;
        }
        bool is_valid_queen_move(int init_x,int init_y,int final_x,int final_y,char p){
            if(p=='q'){
                if(is_valid_rook_move(init_x,init_y,final_x,final_y,'r') || is_valid_bishop_move(init_x,init_y,final_x,final_y,'b')){
                    return true;
                }
            }
            if(p=='Q'){
                if(is_valid_rook_move(init_x,init_y,final_x,final_y,'R') || is_valid_bishop_move(init_x,init_y,final_x,final_y,'B')){
                    return true;
                }
            }
            return false;
        }
        bool is_valid_king_move(int init_x,int init_y,int final_x,int final_y,char p){

            if(p=='k'){
               
                if(std::abs(init_x-final_x)<=1 && std::abs(init_y-final_y)<=1){
                    if(piece[final_x][final_y]=='.' || !std::islower(piece[final_x][final_y])){
                        return true;
                    }
                }
            }
            if(p=='K'){
                if(std::abs(init_x-final_x)<=1 && std::abs(init_y-final_y)<=1){
                    if(piece[final_x][final_y]=='.' || !std::isupper(piece[final_x][final_y])){
                        
                        return true;
                    }
                }
            }
            return false;
        }
        bool is_check(char turn){
            if (turn=='w'){

                for(int i=0;i<8;i++){
                    for(int j=0;j<8;j++){
                        if (std::isupper(piece[i][j])){
                            if(is_valid_move(i,j,kx,ky,piece[i][j])){

                                return true;
                            }
                        }
                    }
                }
            }
            if(turn=='b'){

                for(int i=0;i<8;i++){
                    for(int j=0;j<8;j++){
                        if (std::islower(piece[i][j])){
                            if(is_valid_move(i,j,KX,KY,piece[i][j])){
                                return true;
                                
                            }
                        }
                    }
                }
            }
            return false;
        }
        bool can_castle(int init_x,int init_y,int final_x,int final_y,char p){
            if (p == 'k' && wking_unmoved){
                if(init_x==4 && init_y == 0){
                    if(final_x==2 && final_y==0 && piece[1][0]=='.'&& piece[2][0]=='.'&& piece[3][0]=='.' 
                        || final_x==6 && final_y==0 && piece[5][0]=='.'&& piece[6][0]=='.'){
                            std::cout<<"can castle";
                            return true;
                        }
                }
            }
            if (p == 'K' && bking_unmoved){
                if(init_x==4 && init_y == 7){
                    if(final_x==2 && final_y==7 && piece[1][7]=='.'&& piece[2][7]=='.'&& piece[3][7]=='.' 
                        || final_x==6 && final_y==7 && piece[5][7]=='.'&& piece[6][7]=='.'){
                            std::cout<<"can castle";
                            return true;
                        }
                }
            }
            
            
            return false;
        }
        bool is_valid_move(int init_x,int init_y,int final_x,int final_y,char p){
            if(p=='p' || p=='P'){
                return is_valid_pawn_move(init_x,init_y,final_x,final_y,p);
            }
            else if(p=='r' || p=='R'){
                return is_valid_rook_move(init_x,init_y,final_x,final_y,p);
            }
            else if(p=='b' || p=='B'){
                return is_valid_bishop_move(init_x,init_y,final_x,final_y,p);
            }
            else if(p=='q' || p=='Q'){
                return is_valid_queen_move(init_x,init_y,final_x,final_y,p);
            }
            else if(p=='k' || p=='K'){
                return is_valid_king_move(init_x,init_y,final_x,final_y,p) || can_castle(init_x,init_y,final_x,final_y,p);
            }
            else if(p=='n' || p=='N'){
                return is_valid_knight_move(init_x,init_y,final_x,final_y,p);
            }
            else{
                return false;
            }
            
        }
        bool leaves_on_check(int init_x,int init_y,int final_x,int final_y,char p, char turn){
            char temp_cap = piece[final_x][final_y];
            piece[init_x][init_y]='.';
            piece[final_x][final_y]=p;
            get_king();
            bool is_oncheck= is_check(turn);
            
            piece[init_x][init_y]=p;
            piece[final_x][final_y]=temp_cap;
            
            return is_oncheck;
        }
        std::vector<std::vector<int>> allowedpos(int init_x,int init_y,char p, char turn){
            std::vector<std::vector<int>> allowedpostions;
            for(int i=0; i<8 ; i++){
                for(int j=0; j<8;j++){
                    if(i==init_x && j== init_y ){
                     continue;
                    }   
                    if(is_valid_move(init_x,init_y,i,j,p) && !leaves_on_check(init_x,init_y,i,j,p,turn) ){
                            allowedpostions.push_back({i,j});
                    }
                }
            }
            return allowedpostions;
        }
        std::vector<moves> check_all(char turn){
            all_moves.clear();
            char p;
            
            for(int i =0;i<8;i++){
               for(int j=0;j<8;j++){
                
                if((turn=='w' && islower(piece[i][j]))
                    || turn=='b' && isupper(piece[i][j]))
                    {
                        p=piece[i][j];
                        for(auto postions : allowedpos(i,j,p,turn)){
                            all_moves.push_back({p,i,j,postions[0], postions[1]});
                        }

                        
                    }
               }
            }
                
            return all_moves;
        }
        bool check_mate(char turn){
            if(is_check(turn)){
                if(check_all(turn).empty()){
                return true;
            }
            } 
            return false;

        }
        bool stalemate(char turn){
              if(!is_check(turn)){
                if(check_all(turn).empty()){
                return true;
            }
            }
            return false;

        }
        void print_moved_pieces(){

            for(int i =0;i<stored_moves.size();i++){
               
                std::cout << stored_moves[i].p<< " " << stored_moves[i].from_x << " "<<stored_moves[i].from_y<< " "<<stored_moves[i].to_x<< " "<<stored_moves[i].to_y<< stored_moves[i].q<< stored_moves[i].turn <<std::endl ;
                
            
            
        }
        }
        void print_all_moves_on_board(char turn){
            check_all(turn);

            for(int i =0;i<all_moves.size();i++){
               
                std::cout << all_moves[i].p<< " " << all_moves[i].from_x << " "<<all_moves[i].from_y<< " "<<all_moves[i].to_x<< " "<<all_moves[i].to_y<<std::endl ;
                
            
            
        }
        }

        void reset_move(){
            stored_moves.clear();
            for(int i =0; i<8 ; i++ ){
                for(int j=0 ; j<8; j++ ){
                    piece[i][j]=default_postion[i][j];
                }
            }

        }
        int  points(){
            int wpoints=0;
            int bpoints=0;
            char x;
             for(int i =0; i<8 ; i++ ){
                for(int j=0 ; j<8; j++ ){
                    x=piece[i][j];
                    if(x=='p'){
                        wpoints++;
                    }
                    else if(x=='b'){
                        wpoints=wpoints+3;
                    }
                     else if(x=='n'){
                        wpoints=wpoints+3;
                    }
                     else if(x=='r'){
                        wpoints=wpoints+5;
                    }
                     else if(x=='q'){
                        wpoints=wpoints+9;
                    }
                    else if (x=='P')
                    {
                        bpoints++;
                    }
                     else if (x=='B')
                    {
                        bpoints=bpoints+3;
                    }
                     else if (x=='N')
                    {
                        bpoints=bpoints+3;
                    }
                     else if (x=='R')
                    {
                        bpoints=bpoints+5;
                    }
                     else if (x=='Q')
                    {
                        bpoints=bpoints+9;
                    }
                 
                    
                    
                        
                }
            }
            return wpoints-bpoints;
        }
        
        std::string converter_files(int final_x){
            std::string col;
           switch (final_x)
                {
                case 0:
                    col = 'a';
                    break;
                case 1:
                    col = 'b';
                    break;
                case 2:
                    col = 'c';
                    break;
                case 3:
                    col = 'd';
                    break;
                case 4:
                    col = 'e';
                    break;
                case 5:
                    col = 'f';
                    break;
                case 6:
                    col = 'g';
                    break;
                case 7:
                    col = 'h';
                    break;
                default:
                    col="";
                    break;
                }
                

                return col;
               

        }
        std::string converter_ranks(int final_y){
            std::string rol;
             switch (final_y)
                {
                case 0:
                    rol = '1';
                    break;
                case 1:
                    rol = '2';
                    break;
                case 2:
                    rol = '3';
                    break;
                case 3:
                    rol = '4';
                    break;
                case 4:
                    rol = '5';
                    break;
                case 5:
                    rol = '6';
                    break;
                case 6:
                    rol = '7';
                    break;
                case 7:
                    rol = '8';
                    break;
                  default:
                    rol="";
                    break;

                }
                return rol;
        }
        void converter_finalise(){
            std::string col;
            std::string rol;
            std::string colrol="null";
            std::string cross="x";
            auto sm = stored_moves;
            int init_x= sm.back().from_x;
            int init_y= sm.back().from_y;
            int final_x= sm.back().to_x;
            int final_y= sm.back().to_y;
            char p = sm.back().p;
            char turn = sm.back().turn;
            char q = sm.back().q;
            col=converter_files(final_x);
            rol=converter_ranks(final_y); 

                
             if(q=='.'){
                if(p=='p'|| p=='P'){
                    colrol= col+rol;
                
                }else{
                    colrol=p+col+rol;
                }
             }
             else{
                if(p!='p' && p!='P'){
                    colrol= p + cross +col+rol ;
                }
                else{
                    std::string extra= converter_files(init_x);
                    colrol= extra + cross+col+rol;
                }

             }
            notations.push_back({colrol,turn});

        }
        void undo_move(){
            undo=true;
            setpiece(stored_moves.back().to_x,stored_moves.back().to_y,stored_moves.back().from_x,stored_moves.back().from_y,stored_moves.back().p,stored_moves.back().turn);
            piece[stored_moves.back().to_x][stored_moves.back().to_y]=stored_moves.back().q;
            stored_moves.pop_back(); 
            notations.pop_back();
            undo=false;
        }
        int get_notation_size(){
            return notations.size();
        }
        moves random_move_select(){
                std::random_device dev;
                std::mt19937 gen(dev());
                int a = all_moves.size();
                std::uniform_int_distribution<> dist(0,a);
                int rnd = dist(gen);
                return all_moves[rnd];
            }
        void draw_notations(sf::RenderWindow &window ,int scrolloffset,int items){
           if(!notations.empty()){
                 for(int i = scrolloffset; i< scrolloffset+items && i< get_notation_size();i++  ){
                    int x;
                    sf::Text notation_text(font,notations[i].syntax ,20);
                    if(notations[i].turn=='w'){x=width+50;}else{x=width+200;}
                
                notation_text.setPosition({
                    x*1.0f,
                    height/2 + (i - scrolloffset)/2 * 30
                });
                window.draw(notation_text);
            }
           }
        }
   
   
        
        void draw_piece(sf::RenderWindow &window)
        {
            for (int i=0;i<8;i++){
                for(int j =0;j<8;j++){
                switch (piece[i][j])
                {
                case 'p':
                    wpawn_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(wpawn_sprite);
                    break;
                case 'P':
                    bpawn_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(bpawn_sprite);
                    break;
                case 'r':
                    wrook_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(wrook_sprite);
                    break;
                case 'R':
                    brook_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(brook_sprite);
                    break;
                case 'n':
                    wknight_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(wknight_sprite);
                    break;
                case 'N':
                    bknight_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(bknight_sprite);
                    break;
                case 'b':
                    wbishop_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(wbishop_sprite);
                    break;
                case 'B':
                    bbishop_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(bbishop_sprite);
                    break;
                case 'q':
                    wqueen_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(wqueen_sprite);
                    break;
                case 'Q':
                    bqueen_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(bqueen_sprite);
                    break;
                case 'k':
                    wking_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(wking_sprite);
                    break;
                case 'K':
                    bking_sprite.setPosition({i*cellsizex,j*cellsizey});
                    window.draw(bking_sprite);
                    break;
                
                default:
                    break;
                }
                }

                    
      
        }
    }
        void draw_rol_col(sf::RenderWindow &window){
            sf::Text row_text_A(font,"A",20);
            sf::Text row_text_B(font,"B",20);
            sf::Text row_text_C(font,"C",20);
            sf::Text row_text_D(font,"D",20);
            sf::Text row_text_E(font,"E",20);
            sf::Text row_text_F(font,"F",20);
            sf::Text row_text_G(font,"G",20);
            sf::Text row_text_H(font,"H",20);
            sf::Text row_text_1(font,"1",20);
            sf::Text row_text_2(font,"2",20);
            sf::Text row_text_3(font,"3",20);
            sf::Text row_text_4(font,"4",20);
            sf::Text row_text_5(font,"5",20);
            sf::Text row_text_6(font,"6",20);
            sf::Text row_text_7(font,"7",20);
            sf::Text row_text_8(font,"8",20);
                        
            row_text_A.setPosition({
                (0 * cellsizex) + (cellsizex - 20) / 2.f,
                height
            });
            row_text_B.setPosition({
                (1 * cellsizex) + (cellsizex - 20) / 2.f,
                height
            });
            row_text_C.setPosition({
                (2 * cellsizex) + (cellsizex - 20) / 2.f,
                height
            });
            row_text_D.setPosition({
                (3 * cellsizex) + (cellsizex - 20) / 2.f,
                height
            });
            row_text_E.setPosition({
                (4 * cellsizex) + (cellsizex - 20) / 2.f,
                height
            });
            row_text_F.setPosition({
                (5 * cellsizex) + (cellsizex - 20) / 2.f,
                height
            });
            row_text_G.setPosition({
                (6 * cellsizex) + (cellsizex - 20) / 2.f,
                height
            });
            row_text_H.setPosition({
                (7 * cellsizex) + (cellsizex - 20) / 2.f,
                height
            });
            row_text_1.setPosition({
                width + 7,
                (0 * cellsizey) + (cellsizey - 20) / 2.f
            });
            row_text_2.setPosition({
                width + 7,
                (1 * cellsizey) + (cellsizey - 20) / 2.f
            });
            row_text_3.setPosition({
                width + 7,
                (2 * cellsizey) + (cellsizey - 20) / 2.f
            });

            row_text_4.setPosition({
                width + 7,
                (3 * cellsizey) + (cellsizey - 20) / 2.f
            });

            row_text_5.setPosition({
                width + 7,
                (4 * cellsizey) + (cellsizey - 20) / 2.f
            });

            row_text_6.setPosition({
                width + 7,
                ( 5 * cellsizey) + (cellsizey - 20) / 2.f
            });

            row_text_7.setPosition({
                width + 7,
                (6 * cellsizey) + (cellsizey - 20) / 2.f
            });

            row_text_8.setPosition({
                width + 7,
                (7 * cellsizey) + (cellsizey - 20) / 2.f
            });
        



       

            window.draw(row_text_A);
            window.draw(row_text_B);
            window.draw(row_text_C);
            window.draw(row_text_D);
            window.draw(row_text_E);
            window.draw(row_text_F);
            window.draw(row_text_G);
            window.draw(row_text_H);
            window.draw(row_text_1);
            window.draw(row_text_2);
            window.draw(row_text_3);
            window.draw(row_text_4);
            window.draw(row_text_5);
            window.draw(row_text_6);
            window.draw(row_text_7);
            window.draw(row_text_8);
            window.draw(border);

        }
        void draw_menu(sf::RenderWindow &window, int gap_x, int gap_y){
            button1.setSize({125,30});
            button1.setPosition({border.getPosition().x+10 ,height-50});
            button1.setFillColor(sf::Color(53, 70, 65));
            button2=button1;
            
            button2.setPosition({button1.getPosition().x+ button1.getSize().x + 7, button1.getPosition().y});
            sf::Text undo_text(font,"UNDO",20);
            
            undo_text.setPosition({button1.getPosition().x +10, button1.getPosition().y+2.5f } );
            sf::Text reset_text(font,"RESET",20);
            
            reset_text.setPosition({button2.getPosition().x +10, button2.getPosition().y+2.5f } );
            sf::Text white_text(font,"White",12);
            sf::Text black_text(font,"Black",12);
            sf::Text white_points_text(font,std::to_string(points()),20);
            sf::Text black_points_text(font,std::to_string((-1)*points()),20);

            button3.setFillColor(button1.getFillColor());
            button4.setFillColor(button1.getFillColor());
            button3.setSize({125,40});
            button4.setSize({125,40});
            button3.setPosition({button1.getPosition().x,height/3});
            button4.setPosition({button2.getPosition().x,height/3});
            white_text.setPosition({button3.getPosition().x+5, button3.getPosition().y});
            black_text.setPosition({button4.getPosition().x+5, button4.getPosition().y});
            white_points_text.setPosition({
                button3.getPosition().x + button3.getSize().x - 30,
                button3.getPosition().y + 5
            });  
            black_points_text.setPosition({
                button4.getPosition().x + button4.getSize().x - 30,
                button4.getPosition().y + 5
            });            
            window.draw(button1);
            window.draw(button2);
            window.draw(button3);
            window.draw(button4);
            window.draw(white_text);
            window.draw(black_text);
            window.draw(white_points_text);
            window.draw(black_points_text);
            window.draw(undo_text);
            window.draw(reset_text);
        }  
        void draw_allowedpostions(sf::RenderWindow &window, std::vector<std::vector<int>> allowedposs){
            sf::CircleShape dot;
            dot.setRadius(10);
            dot.setFillColor(sf::Color(132, 204, 22));
            if(!undot){
                for(int i =0; i<allowedposs.size();i++){
            dot.setPosition(sf::Vector2f(allowedposs[i][0]*cellsizex + (cellsizex - dot.getRadius() * 2) / 2,allowedposs[i][1]*cellsizex + (cellsizex - dot.getRadius() * 2) / 2));
            window.draw(dot);
          }
            }
          } 
    };