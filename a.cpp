#include<iostream>

template<typename T>
struct Control_Block
{
    Control_Block():_count(1){}
    int _count;
};

template<typename T>
class Shared_Ptr
{
public:
    Shared_Ptr(T* p):_ptr(p),_controPtr(nullptr){
        if(p)
        {
            _controPtr=new Control_Block<T>();
        }
    }
    void release()
    {
        if(_controPtr)
        {
            if(--_controPtr->_count == 0)
            {
                delete _ptr;delete _controPtr;
            }
        }
        _ptr=nullptr;_controPtr=nullptr;
    }
    ~Shared_Ptr(){release();}

    Shared_Ptr(const Shared_Ptr& p):_controPtr(p._controPtr),_ptr(p._ptr)
    {
        if(_controPtr)_controPtr->_count++;
    }

    Shared_Ptr& operator=(const Shared_Ptr& p)
    {
        if(&p!=this)
        {
            release();
            _ptr=p._ptr;_controPtr=p._controPtr;
            if(_controPtr)_controPtr->_count++;
        }
        return *this; 
    }

    Shared_Ptr(Shared_Ptr&& p):_controPtr(p._controPtr),_ptr(p._ptr)
    {
        p._ptr=nullptr;p._controPtr=nullptr;
    }

    Shared_Ptr& operator=(Shared_Ptr&& p)
    {
        if(&p!=this)
        {
            release();
            _controPtr=p._controPtr;_ptr=p._ptr;
            p._ptr=nullptr;p._controPtr=nullptr;
        }
        return *this;
    }

    int use_count()
    {
        return _controPtr ? _controPtr->_count : 0;
    }

    T* operator->()
    {
        return _ptr;
    }
    T& operator*()
    {
        return *_ptr;
    }

    void reset(T* p=nullptr)
    {
        if(p)
        {
            release();
            _ptr=p;
            _controPtr=new Control_Block<T>(); 
        }
        else
        {
            release();
        }
    }
private:
    Control_Block<T>* _controPtr;
    T* _ptr;
};

// 测试类
class Test {
public:
    Test(int val) : value(val) {
    }
    int value;
};


int main()
{
    Test* p1=new Test(1);
    Test* p2=new Test(1);
    Test* p3=new Test(1);
    Test* p4=new Test(1);
    Shared_Ptr<Test> s1(p1);
     Shared_Ptr<Test> s2(p2);
      Shared_Ptr<Test> s3(p3);
      Shared_Ptr<Test> s4(p4);

      s4=s3;

      s3=std::move(s2);  
      std::cout << s1.use_count();
      std::cout << s2.use_count();
      std::cout << s3.use_count();
      std::cout << s4.use_count();
    return 0;
}