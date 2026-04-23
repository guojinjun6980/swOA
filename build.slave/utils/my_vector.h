#ifndef MY_VECTOR_H
#define MY_VECTOR_H
#include<cassert>
#include<iostream>
#include <vector>

template < class T>
class my_vector {
  public:
    typedef T * iterator;

    my_vector();
    my_vector(int size, T const& a);
    my_vector(const my_vector<T> & a);
    ~my_vector();
    size_t size() const;
    size_t capacity() const;
    size_t max_capacity() const;
    void push_back(const T& val);
    void insert(size_t pos, const T& val);
    void resize(size_t s);
    void clear();
    void pop_back();
    void set_data(T* data,size_t length);
    T* data();
    T& operator[](int index);
    my_vector<T>& operator=(const my_vector<T>& a);
    bool empty() const;
    iterator begin() const;
    iterator end() const;
  private:
    bool release;
    size_t  _size;
    size_t  _capacity;
    T*      _buf;
    const size_t _max_capacity = 65536;
};
  template<class T>
my_vector<T>::my_vector()
{   
  _size = 0;
  _buf = malloc(sizeof(T)*10);
  _capacity = 10;
  release = true;
}

  template<class T>
my_vector<T>::my_vector(int s, const T& a)
{   
  if (s > _max_capacity) {
    s = _max_capacity;
  }
  _size = s;
  _capacity = 10;
  while (_capacity < _size) {
    _capacity *= 2;
  }
  _buf = malloc(sizeof(T)*_capacity);
  for (size_t i = 0; i < _size; i++) {
    _buf[i] = a;
  }
  release = true;
}
  template<class T>
my_vector<T>::my_vector(const my_vector<T> & a)
{
  _size = a._size;
  _capacity = a._capacity;
  _buf = malloc(sizeof(T)*_capacity);
  for (size_t i = 0; i < _size; i++) {
    _buf[i] = a._buf[i];
  }
  release = true;
}


  template<class T>
my_vector<T>::~my_vector()
{
  if(release) free(_buf);
}

template<class T>
size_t my_vector<T>::size() const
{
  return _size;
}

template<class T>
size_t my_vector<T>::capacity() const
{
  return _capacity;
}
template<class T>
size_t my_vector<T>::max_capacity() const
{
  return _max_capacity;
}
  template<class T>
T& my_vector<T>::operator[](int index)
{
  assert(index >= 0 && index < _size);
  return _buf[index];
}

  template<class T>
void my_vector<T>::push_back(const T& val)
{
  if (_size < _capacity) {
    _buf[_size] = val;
    _size++;
    return ;
  } else if (_size == _max_capacity) {
    return ;
  }
  _capacity *= 2;
  if (_capacity >= _max_capacity) {
    _capacity = _max_capacity;
  }
  T * tmp = malloc(sizeof(T)*_capacity);
  for (size_t i = 0; i < _size; i++) {
    tmp[i] = _buf[i];
  }
  tmp[_size] = val;
  _size++; 
  free(_buf);
  _buf = tmp; 
}
  template<class T>
void my_vector<T>::insert(size_t pos, const T& val)
{
  if(pos!=0 && pos!=1) printf("err 1 pos in my_vector,pos=%d\n",pos);
  if(pos!=_size) printf("err 2 pos in my_vector,pos=%d\n",pos);
  _buf[_size] = val;
  _size++;
  return ;
}

  template<class T>
void my_vector<T>::resize(size_t s)
{
  if(s<_capacity) return;
  _capacity = s;
  if (_capacity >= _max_capacity) {
    _capacity = _max_capacity;
  }
  T * tmp = malloc(sizeof(T)*_capacity);
  for (size_t i = 0; i < _size; i++) {
    tmp[i] = _buf[i];
  }
  free(_buf);
  _buf = tmp; 
}

  template<class T>
void my_vector<T>::clear()
{
  _size=0;
}


  template<class T>
void my_vector<T>::pop_back()
{
  assert(_size > 0);
  _size--;
}

  template<class T>
void my_vector<T>::set_data(T* data,size_t length)
{
  free(_buf);
  _buf = data;
  _capacity = length;
  _size = length;
  release = false;
}








  template<class T>
T* my_vector<T>::data()
{
  return _buf;
}

template<class T>
bool my_vector<T>::empty() const
{
  if (_size == 0) {
    return true;
  }
  return false;
}
// 迭代器的实现
template<class T>
typename my_vector<T>::iterator my_vector<T>::begin() const
{
  return _buf;
}
template<class T>
typename my_vector<T>::iterator my_vector<T>::end() const
{
  return _buf + _size;
}
  template<class T>
my_vector<T>& my_vector<T>::operator=(const my_vector<T> & a)
{
  if (this == &a) {
    return *this ;
  }
  free(_buf);
  _size = a._size;
  _capacity = a._capacity;
  _buf = malloc(sizeof(T)*_capacity);
  for (size_t i = 0; i < _size; i++) {
    _buf[i] = a._buf[i];
  }
  return *this;
}
#endif
