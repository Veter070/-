#include <iostream>
#include "static_sum.h"

using namespace std;

namespace lab {
    void printStaticSum(int number) {
        // Инициализируется один раз и сохраняет значение между вызовами.
        static int previous = 0;
        cout << number << " + " << previous << " = "
             << number + previous << endl;
        previous = number;
    }
}
