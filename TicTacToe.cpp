#include<iostream>
#include <ctime>

using namespace std;


void draw(char array[3][3])
    {
        // Отрисовка поля
        cout<<'\n'<<"-------------"<<'\n';
        for(int i=0;i<3;i++)
            {
                cout<<"| ";
                for(int j=0;j<3;j++)
                {
                    cout<<array[i][j]<<" | ";
                }
                cout<<'\n'<<"-------------"<<'\n'; 
            }
    }

int win(char arr[3][3])
    {
        // По горизонтали
        if(arr[0][0]==arr[0][1] and arr[0][1]==arr[0][2] and (arr[0][1]=='X' or arr[0][1]=='O')){cout<<"Победили "<<arr[0][1]<<'\n'; return false;}
        if(arr[1][0]==arr[1][1] and arr[1][1]==arr[1][2] and (arr[1][1]=='X' or arr[1][1]=='O')){cout<<"Победили "<<arr[1][1]<<'\n'; return false;}
        if(arr[2][0]==arr[2][1] and arr[2][1]==arr[2][2] and (arr[2][1]=='X' or arr[2][1]=='O')){cout<<"Победили "<<arr[2][1]<<'\n'; return false;}

        // По вертикали
        if(arr[0][0]==arr[1][0] and arr[1][0]==arr[2][0] and (arr[1][0]=='X' or arr[1][0]=='O')){cout<<"Победили "<<arr[1][0]<<'\n'; return false;}
        if(arr[0][1]==arr[1][1] and arr[1][1]==arr[2][1] and (arr[1][1]=='X' or arr[1][1]=='O')){cout<<"Победили "<<arr[1][1]<<'\n'; return false;}
        if(arr[0][2]==arr[1][2] and arr[1][2]==arr[2][2] and (arr[1][2]=='X' or arr[1][2]=='O')){cout<<"Победили "<<arr[1][2]<<'\n'; return false;}

        // Накрест
        if(arr[0][0]==arr[1][1] and arr[1][1]==arr[2][2] and (arr[1][1]=='X' or arr[1][1]=='O')){cout<<"Победили "<<arr[1][1]<<'\n'; return false;}
        if(arr[0][2]==arr[1][1] and arr[1][1]==arr[2][0] and (arr[1][1]=='X' or arr[1][1]=='O')){cout<<"Победили "<<arr[1][1]<<'\n'; return false;}
    }


int main()
{
    int x,y;
    int move=1;
    char sim;
    char array[3][3];
    int map[9]={0, 1, 2, 3, 4, 5, 6, 7, 8};
    int map_copy[9]={0, 1, 2, 3, 4, 5, 6, 7, 8};
    int size = 9;
    int coord;

    int menu;
    cout<<"\n-----Менью-----"<<"\n1.Мультиплеер\n2.Игра с глупым ботом\n3.Игра с умным ботом\n4.Выход\n>> "; cin>>menu;

    // Создание поля
    for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                array[i][j]=' ';
            } 
        }

    switch (menu) {

        case 1:
            {
                draw(array);

                // Игровой цикл
                while (move<10)
                    {
                        if (move%2==1){sim = 'X';}
                        else{sim = 'O';}

                        cout<<"Введите координаты ячейки по X: "; cin>>x;
                        if(x==0){break;}
                        cout<<"Введите координаты ячейки по Y: "; cin>>y;
                        if(y==0){break;}

                        // Для удобства отсчёт координат ведётся с 1 а не с нуля
                        if (array[y-1][x-1]==' ')
                            {
                                array[y-1][x-1] = sim;

                                draw(array); move++;
                                bool stat=win(array); if (stat==false) {break;}
                            }
                        else if (array[y-1][x-1]=='O' or array[y-1][x-1]=='X'){cout<<"Клетка занята"<<'\n';}
                        else {cout<<"Выход за пределы поля"<<'\n';}
                    }
                break;
            } 
            

        case 2:
            {
                draw(array);
                // Игровой цикл
                while (move<11)
                    {
                        if (move==10){cout<<"Ничья"<<endl; break;}

                        //Ход игрока
                        if (move%2==1)
                        {
                            cout<<endl;
                            cout<<"Введите координаты ячейки по X: "; cin>>x;
                            if(x==0){break;}
                            cout<<"Введите координаты ячейки по Y: "; cin>>y;
                            if(y==0){break;}

                            x--;
                            y--;

                            if (array[y][x]==' ')
                                {
                                    array[y][x] = 'X';

                                    draw(array); move++;

                                    // Сдиг списка доступных ячеек
                                    int k=x+y*3;
                                    int tmp = map_copy[k];
                                    int m;
                                    for(int l=0;l<9;l++)
                                    {
                                        if (map[l]==k)
                                            {
                                                m=map[l];
                                                map[l]=map[l+1];
                                                map[l+1]=m;
                                            }
                                    }
                                    size--;

                                    bool stat=win(array); if (stat==false) {break;}
                                
                                }
                            else if (array[y-1][x-1]=='O' or array[y-1][x-1]=='X'){cout<<"Клетка занята"<<"\n";}
                            else {cout<<"Выход за пределы поля"<<"\n\n";}
                        }

                        // Ход бота
                        else
                        {
                            int M=1;
                            while(M==1)
                            {
                                srand(time(0));
                                coord=rand()%size;
                                y=map[coord]/3;
                                x=map[coord]%3;
                                // Здесь прибавлять единицу не нужно
                                array[y][x]='O'; cout<<"\nХод бота: "<<coord<<endl;

                                // Сдиг списка доступных ячеек
                                int k=x+y*3;
                                int tmp = map_copy[k];
                                int m;
                                for(int l=0;l<9;l++)
                                {
                                    if (map[l]==k)
                                        {
                                            m=map[l];
                                            map[l]=map[l+1];
                                            map[l+1]=m;
                                        }
                                }
                                size--; move++; M++;
                            }
                            
                            draw(array);
                            bool stat=win(array); if (stat==false) {break;}
                            
                        }
                    }
                break;
            }

        case 3:
            {
                draw(array);
                // Игровой цикл
                while (move<11)
                    {
                        if (move==10){cout<<"Ничья"<<endl; break;}

                        //Ход игрока
                        if (move%2==1)
                        {
                            cout<<endl;
                            cout<<"Введите координаты ячейки по X: "; cin>>x;
                            if(x==0){break;}
                            cout<<"Введите координаты ячейки по Y: "; cin>>y;
                            if(y==0){break;}

                            x--;
                            y--;

                            if (array[y][x]==' ')
                                {
                                    array[y][x] = 'X';

                                    draw(array); move++;

                                    // Сдиг списка доступных ячеек
                                    int k=x+y*3;
                                    int tmp = map_copy[k];
                                    int m;
                                    for(int l=0;l<9;l++)
                                    {
                                        if (map[l]==k)
                                            {
                                                m=map[l];
                                                map[l]=map[l+1];
                                                map[l+1]=m;
                                            }
                                    }
                                    size--;

                                    bool stat=win(array); if (stat==false) {break;}
                                
                                }
                            else if (array[y-1][x-1]=='O' or array[y-1][x-1]=='X'){cout<<"Клетка занята"<<"\n";}
                            else {cout<<"Выход за пределы поля"<<"\n\n";}
                        }

                        // Ход бота
                        else
                        {
                            int M=1;
                            while(M==1)
                            {
                                if (move==2) 
                                    {
                                    srand(time(0));
                                    coord=rand()%size;
                                    y=map[coord]/3;
                                    x=map[coord]%3;
                                    // Здесь прибавлять единицу не нужно
                                    array[y][x]='O'; cout<<"\nХод бота: "<<coord<<endl;

                                    // Сдиг списка доступных ячеек
                                    int k=x+y*3;
                                    int tmp = map_copy[k];
                                    int m;
                                    for(int l=0;l<9;l++)
                                    {
                                        if (map[l]==k)
                                            {
                                                m=map[l];
                                                map[l]=map[l+1];
                                                map[l+1]=m;
                                            }
                                    }
                                    size--; move++; M++;
                                    }

                                else
                                    {
                                        cout<<"занять центр, а проверять только верхние три клетки";
                                    }

                            }
                            
                            draw(array);
                            bool stat=win(array); if (stat==false) {break;}
                            
                        }
                    }
                break;
            }
        
        case 4: {break;}

        default: {cout<<"Нет такого пункта\n"; break;}
    }

    return 0;
}