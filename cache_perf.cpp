#include <iostream>
#include <thread>
#include <cstdlib>

void work(int32_t* mem, int32_t n, uint64_t *cnt) {
    int32_t sum(0);
    while (true) {
        (*cnt)++;
        sum += mem[std::rand() % n];
    }
}

int main(int argc, char* argv[]) {
    // 1. Launch the thread with arguments

    if(argc != 2) {
        std::cout << "Invalid arguments" << std::endl;
        exit(1);
    }

    int32_t mb = atoi(argv[1]);

    auto n = mb*1024/sizeof(int32_t);
    int32_t *mem = new int32_t[n];
    uint64_t cnt(0);

    for( int i=0; i<n; i++) {
        mem[i] = rand();
    }

    std::thread t(work, mem, n, &cnt);

    t.detach();
    std::this_thread::sleep_for(std::chrono::seconds(20));

    std::cout << mb << "," << cnt << std::endl;
    
    return 0;
}

