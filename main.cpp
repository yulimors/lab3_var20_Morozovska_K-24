//Морозовська Юлія, К-24, компілятор MSVC

#include <iostream>
#include <thread>
#include <vector>
#include <syncstream> 
#include <latch>

using namespace std;

void f(char name, int count) 
{
    for (int i = 1; i <= count; ++i) 
    {
        osyncstream(cout) << "From set " << name << " action " << i << " has been completed" << endl;
    }
}

int main() 
{
    
    const int nt = 4;
    
    const int ca = 9, cb = 5, cc = 5;
    const int cd = 9, ce = 8, cf = 5, cg = 5;
    const int ch = 4, ci = 9, cj = 7;

    cout << "Calculation started." << endl;

    latch latch_a(1);

    latch latch_bc(2);
   
    latch latch_df(2);

    latch latch_eg(2);

    {
        jthread t1([&] {
            f('a', ca);
            latch_a.count_down();

            f('d', cd);
            latch_df.arrive_and_wait();

            f('h', ch);
            });

        jthread t2([&] 
            {
            f('b', cb);
            latch_bc.arrive_and_wait();

            f('f', cf);
            latch_df.arrive_and_wait();

            f('i', ci);
            });

        jthread t3([&] 
            {
            f('c', cc);
            latch_bc.arrive_and_wait();

            f('g', cg);
            latch_eg.arrive_and_wait();

            f('j', cj);
            });

        jthread t4([&] 
            {
            latch_a.wait();

            f('e', ce);

            latch_eg.count_down();
            });
    }
    cout << "Calculation finished." << endl;
    return 0;
}