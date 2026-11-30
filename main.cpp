#include <iostream>
#include "UniquePtr.h"
#include "SharedPtr.h"

using namespace std;

void func_1(UniquePtr<int> up) {
    cout << "\tValue of up = " << *up << endl;
}

void func_2(UniquePtr<int>& up) {
    cout << "\tValue of up = " << *up << endl;
}

template <typename T>
void func_3(UniquePtr<T>& up) {
    cout << *up << endl;
    up.reset();
}

int main() {
    UniquePtr<int> up1(new int(10));
    cout << "\tValue of up1 = " << *up1 << endl;
    func_2(up1);

    int* p = up1.get();
    cout << "\tValue of p = " << *p << endl;

    UniquePtr<int> upMoved(static_cast<UniquePtr<int>&&>(up1));
    cout << "\tValue of upMoved = " << *upMoved << endl;
    func_3(upMoved);

    SharedPtr<int> sp1(new int(100));
    SharedPtr<int> sp2 = sp1;
    SharedPtr<int> sp3 = sp1;

    *sp1 = 1000;
    cout << *sp1 << " " << *sp2 << " " << *sp3 << endl;
    cout << "use_count: " << sp1.use_count() << endl;

    sp1.reset();
    cout << "use_count after sp1.reset(): " << sp2.use_count() << endl;

    system("pause");
    return 0;
}
