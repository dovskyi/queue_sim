//custom queue
#ifndef _queue
#define _queue
#include <iostream>
#include <algorithm>

template <typename T>
struct queue{
        queue(int size);
        ~queue();

        void push(T a);
        T& front();
        T& back();
        void pop();
        T& operator[](int x);
        int gsize();
        bool empty();
        private:
        T* arr;
        int size=0;
        int alloc;
        void resize();
        void shift();
};

template <typename T>
queue<T>::queue(int s): alloc(s){
        if (s>0){
                arr = new T[alloc];
        }
        else {
                throw std::runtime_error("invalid size");
        }
}

template<typename T>
queue<T>::~queue(){
        delete[] arr;
}

template <typename T>
void queue<T>::push(T a){
        if (size+1 > alloc) resize();
        arr[size] = a;
        size++;
}

template <typename T>
T& queue<T>::back(){
        if (size>0){
                return arr[0];
        }
        else throw std::runtime_error("back(): array is empty");
}

template <typename T>
T& queue<T>::front(){
        if (size>0){
                return arr[size-1];
        }
        else throw std::runtime_error("front(): array is empty");
}

template <typename T>
void queue<T>::pop(){
        if (size-1 >= 0) {
                shift();
                size--;
        }
        else {
                throw std::runtime_error("out of elements");
        }
}

template<typename T>
void queue<T>::shift(){
        T temp;
        for (int i=1; i<size; i++) {
               arr[i-1] = arr[i];
        }
}

template <typename T>
int queue<T>::gsize(){
        return size;
}

template <typename T>
bool queue<T>::empty(){
        if (size <= 0){
                return 1;
        }
        else{
                return 0;
        }
}

template <typename T>
void queue<T>::resize(){
        alloc = alloc*2;
        T* temp = new T[alloc];
        std::copy(arr, arr+size, temp);
        delete[] arr;
        arr = new T[alloc];
        std::copy(temp, temp+size, arr);
        delete[] temp;
}

template <typename T>
T& queue<T>::operator[](int x){
        if (x>=0 && x<size){
                return arr[x];
        }
        else{
                throw std::runtime_error("out of range");
        }
}
#endif
