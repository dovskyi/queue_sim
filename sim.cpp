//////////////////////////////////////////////////////
//Author: dovskyi
//CPS
//2026/02/16
//////////////////////////////////////////////////////

#include <iostream>
#include <stdlib.h>
#include <fstream>
#include "queue.h"

#define day_len 120
#define randa (rand()%4)
#define rands (rand()%4)

std::fstream file("OUTPUT.txt", std::ios::trunc | std::ios::out);

struct customer{
        customer() = default;
        customer(int s, int w, int n): service(s), wait(w), num(n){};
        int service;
        int wait;
        int num;
};

queue<customer> line(1);

void max_size(int* max){
        if (line.gsize()>*max){
                *max = line.gsize();
        }
}

void max_waittime(int* max, int a){
        if(a>*max){
                *max = a;
        }
}

int  main(){
        int customer_num=0;
        int arrival;
        int max_line = 0;
        int max_wait = 0;
        int*p_line = &max_line;
        int*p_wait = &max_wait;


        srand(time(0));

        arrival = randa;
        customer_num++;
        for (int i=1; i<=day_len; i++) {
                file<<"Minute "<<i<<":";
                if (arrival < 0){
                        line.push(customer(rands, i, customer_num));
                        file<<" Customer "<<line.front().num<<" walked in."
                                <<" Service time "<<line.front().service+1<<" minutes.";
                        arrival = randa;
                        customer_num++;
                }
                else {
                        arrival--;
                }

                if (!line.empty()){
                        if (line.back().service < 0){
                                file<<" Customer "<<line.back().num<<" has left."
                                        <<" Waiting time "<<i-line.back().wait<<" minutes.";
                                max_waittime(p_wait, i-line.back().wait);
                                line.pop();
                                if (!line.empty()){
                                        file<<" Servicing customer "<<line.back().num<<" now.";
                                }
                        }
                        else {
                                line.back().service--;
                        }
                }
                file<<"\n";
                max_size(p_line);
        }
        file<<"\nSimulation has ended\n";
        file<<"Max line size: "<<max_line<<"\n";
        file<<"Max customer wait time: "<<max_wait<<"\n";

        file.close();

        p_line = NULL;
        p_wait = NULL;

        return 0;}
