#include <iostream>
using namespace std;

// 懒汉式单例
class Singleton {
private:
    Singleton() {}

public:
    static Singleton& Get() {
        static Singleton instance; //局部静态变量的初始化是 编译器保证线程安全
        return instance;
    }

    void fun() { cout << "Singleton::fun called" << endl; }

    Singleton(const Singleton&) = delete; //禁止copy
    Singleton& operator=(const Singleton&) = delete; // 禁止赋值
};

// 饿汉式单例
class Singleton1 {
private:
    Singleton1() {}
    static Singleton1 s_Instance1;

public:
    static Singleton1& Get() {
        return s_Instance1;
    }

    void fun() { cout << "Singleton1::fun called" << endl; }

    Singleton1(const Singleton1&) = delete;
    Singleton1& operator=(const Singleton1&) = delete;
};

Singleton1 Singleton1::s_Instance1;

int main() {
    // =======================
    // 测试懒汉式 Singleton
    // =======================
    Singleton& s1 = Singleton::Get();
    Singleton& s2 = Singleton::Get();

    cout << "Singleton address s1: " << &s1 << endl;
    cout << "Singleton address s2: " << &s2 << endl;

    if (&s1 == &s2)
        cout << "Lazy Singleton test passed: only one instance!" << endl;
    else
        cout << "Lazy Singleton test failed!" << endl;

    s1.fun(); // 功能性测试

    // =======================
    // 测试饿汉式 Singleton1
    // =======================
    Singleton1& s3 = Singleton1::Get();
    Singleton1& s4 = Singleton1::Get();

    cout << "Singleton1 address s3: " << &s3 << endl;
    cout << "Singleton1 address s4: " << &s4 << endl;

    if (&s3 == &s4)
        cout << "Eager Singleton test passed: only one instance!" << endl;
    else
        cout << "Eager Singleton test failed!" << endl;

    s3.fun(); // 功能性测试

    // =======================
    // 拷贝/赋值保护测试
    // =======================
    // 以下语句如果取消注释，编译会报错
    // Singleton copyTest = s1;  // 拷贝构造禁止
    // Singleton1 copyTest1 = s3;
}