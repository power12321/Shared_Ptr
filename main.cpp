#include <iostream>
#include<memory>
// 控制块结构
struct ControlBlock {
    int ref_count;
    ControlBlock() : ref_count(1) {}
};

// 简化版的 shared_ptr 实现
template <typename T>
class SimpleSharedPtr {
private:
    T* ptr;                // 指向管理的对象
    ControlBlock* control; // 指向控制块

    // 释放当前资源
    void release() {
        if (control) {
            control->ref_count--;
            if (control->ref_count == 0) {
                delete ptr;
                delete control;
            }
        }
        ptr = nullptr;
        control = nullptr;
    }

public:
    // 默认构造函数
    SimpleSharedPtr() : ptr(nullptr), control(nullptr) {
    }

    // 参数化构造函数
    explicit SimpleSharedPtr(T* p) : ptr(p) {
        if (p) {
            control = new ControlBlock();
        } else {
            control = nullptr;
        }
    }

    // 拷贝构造函数
    SimpleSharedPtr(const SimpleSharedPtr& other) : ptr(other.ptr), control(other.control) {
        if (control) {
            control->ref_count++;
        }
    }

    // 拷贝赋值操作符
    SimpleSharedPtr& operator=(const SimpleSharedPtr& other) {
        if (this != &other) {
            release();
            ptr = other.ptr;
            control = other.control;
            if (control) {
                control->ref_count++;
            }
        }
        return *this;
    }

    // 移动构造函数
    SimpleSharedPtr(SimpleSharedPtr&& other) noexcept : ptr(other.ptr), control(other.control) {
        other.ptr = nullptr;
        other.control = nullptr;
    }

    // 移动赋值操作符
    SimpleSharedPtr& operator=(SimpleSharedPtr&& other) noexcept {
        if (this != &other) {
            release();
            ptr = other.ptr;
            control = other.control;
            other.ptr = nullptr;
            other.control = nullptr;
        }
        return *this;
    }

    // 析构函数
    ~SimpleSharedPtr() {
        release();
    }

    // 解引用操作符
    T& operator*() const {
        return *ptr;
    }

    // 箭头操作符
    T* operator->() const {
        return ptr;
    }

    // 获取引用计数
    int use_count() const {
        return control ? control->ref_count : 0;
    }

    // 获取裸指针
    T* get() const {
        return ptr;
    }

    // 重置指针
    void reset(T* p = nullptr) {
        release();
        ptr = p;
        if (p) {
            control = new ControlBlock();
        } else {
            control = nullptr;
        }
    }
};

// 测试类
class Test {
public:
    Test(int val) : value(val) {
    }
    int value;
};

int main() {
    Test* p1=new Test(1);
    Test* p2=new Test(1);
    Test* p3=new Test(1);
    Test* p4=new Test(1);
    SimpleSharedPtr<Test> s1(p1);
     SimpleSharedPtr<Test> s2(p2);
      SimpleSharedPtr<Test> s3(p3);
      SimpleSharedPtr<Test> s4(p4);

      s4=s3;

      s3=std::move(s2);  
      std::cout << s1.use_count();
      std::cout << s2.use_count();
      std::cout << s3.use_count();
      std::cout << s4.use_count();

    // Test* p1=new Test(1);
    // Test* p2=new Test(1);
    // Test* p3=new Test(1);
    // Test* p4=new Test(1);
    // std::shared_ptr<Test> s1(p1);
    //  std::shared_ptr<Test> s2(p2);
    //   std::shared_ptr<Test> s3(p3);
    //   std::shared_ptr<Test> s4(p4);

    //   s4=s3;

    //   s3=std::move(s2);  
    //   std::cout << s1.use_count();
    //   std::cout << s2.use_count();
    //   std::cout << s3.use_count();
    //   std::cout << s4.use_count();
    return 0;
}