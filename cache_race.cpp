#include <iostream>
#include <thread>
#include <cstdlib>

bool do_start(false);
bool do_exit(false);

#define SIZE 16*1024

char buff1[SIZE];

uint64_t cnt1(0);
uint64_t even1(0);




uint64_t cnt2(0); 
uint64_t even2(0);

char buff2[SIZE];
char buff3[SIZE];


void work(uint32_t* rnd, uint64_t *cnt, uint64_t *res) {
    while (true) {
        (*cnt)++;
        *rnd = (*cnt) % 2;
        if(*rnd == 0) {
            (*res)++;
        }
        if (do_exit)
            return;
    }
}

void work1(uint64_t *cnt, uint64_t *even) {
    while (true) {
        if(!do_start)
            continue;
        (*cnt)++;
        if((*cnt)%2 == 0) {
            (*even)++;
        }
        if (do_exit)
            return;
    }
}


int main(int argc, char* argv[]) {
    // 1. Launch the thread with arguments

    for( auto i=0;i<sizeof(buff1); i++) {
        buff1[i] = i%100;
        buff2[i] = i%100;
        buff3[i] = i%100;
    }

 //   std::thread t1(work, &rnd1, &cnt1, &res1);
 //   std::thread t2(work, &rnd2, &cnt2, &res2);
    std::thread t1(work1, &cnt1, &even1);
    std::thread t2(work1, &cnt2, &even2);
    std::this_thread::sleep_for(std::chrono::seconds(1));
    do_start = true;


    std::this_thread::sleep_for(std::chrono::seconds(10));
    do_exit = true;
    
    t1.join();
    t2.join();


    //std::cout << "cnt1: " << cnt1 / 1000000 << "; res1: " << res1 << std::endl;
    //std::cout << "cnt2: " << cnt2 / 1000000 << "; res2: " << res2 << std::endl;
    std::cout << "even1 + even2: " << (even1 + even2) / 1000000 << std::endl;
    std::cout << "cnt1 + cnt2: " << (cnt1 + cnt2) / 1000000 << std::endl;
    
    uint32_t s(0);
    for( auto i=0;i<sizeof(buff1); i++) {
        s += buff1[i] + buff2[i] + buff3[i];
    }
    std::cout << "s=" << s << std::endl;
}