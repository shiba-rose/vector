#ifndef VECTOR_H
#define VECTOR_H

#include <algorithm>
#include <initializer_list>
#include <memory>
#include <new>
#include <stdexcept>

// ---------------------------------------------------------------
// Аллокатор (книга, раздел 19.3.7)
// В книге приведены только объявления четырёх функций.
// ---------------------------------------------------------------
template<typename T> class allocator {
public:
    T* allocate(int n);                    // выделение памяти для n объектов типа T
    void deallocate(T* p, int n);          // освобождение памяти, занятой n объектами типа T с адреса p
    void construct(T* p, const T& v);      // создание объекта типа T со значением v по адресу p
    void destroy(T* p);                    // уничтожение объекта T по адресу p
};

// TODO: в книге тела функций аллокатора не приведены (только упр. 8: через malloc/free
//       и placement new). Здесь минимальные тела на operator new / placement new.
template<typename T> T* allocator<T>::allocate(int n)
{
    return static_cast<T*>(::operator new(n * sizeof(T)));
}
template<typename T> void allocator<T>::deallocate(T* p, int)
{
    ::operator delete(p);
}
template<typename T> void allocator<T>::construct(T* p, const T& v)
{
    ::new (static_cast<void*>(p)) T(v);
}
template<typename T> void allocator<T>::destroy(T* p)
{
    p->~T();
}

// ---------------------------------------------------------------
// vector_base (книга, раздел 19.5.6)
// ---------------------------------------------------------------
template<typename T, typename A>
struct vector_base {
    A alloc;      // распределитель памяти
    T* elem;      // начало выделенной памяти
    int sz;       // количество элементов
    int space;    // размер выделенной памяти

    // TODO: в книге elem{a.allocate(n)}, но a - const A&, а allocate не const;
    //       здесь используется alloc.allocate(n) (alloc объявлен раньше elem).
    vector_base(const A& a, int n)
        : alloc{a}, elem{alloc.allocate(n)}, sz{n}, space{n} {}

    ~vector_base() { alloc.deallocate(elem, space); }

    // TODO: в книге копирование/перемещение vector_base не определено:
    //       неявное копирование поверхностное (см. swap в reserve).
};

// ---------------------------------------------------------------
// vector (книга, разделы 18.2, 18.3, 18.5, 19.2-19.5)
// ---------------------------------------------------------------
template<typename T, typename A = allocator<T>>
class vector : private vector_base<T, A> {
public:
    // Конструктор по умолчанию (19.2.1)
    // TODO: в книге sz{0}, elem{nullptr}, space{0}; при наследовании от vector_base
    //       инициализация идёт через базовый класс (выделяется 0 элементов).
    vector() : vector_base<T, A>(A(), 0) {}

    // Конструктор с количеством элементов (19.3.1)
    // TODO: в книге elem[i]=0 - присваивание в неинициализированную память,
    //       для нечисловых T неверно.
    explicit vector(int s) : vector_base<T, A>(A(), s)
    {
        for (int i = 0; i < this->sz; ++i)
            this->elem[i] = 0;
    }

    // Конструктор со списком инициализации (18.2)
    // TODO: в книге std::copy в неинициализированную память;
    //       для нечисловых T нужен uninitialized_copy.
    vector(std::initializer_list<T> lst)
        : vector_base<T, A>(A(), static_cast<int>(lst.size()))
    {
        std::copy(lst.begin(), lst.end(), this->elem);
    }

    // Копирующий конструктор (18.3.1)
    // TODO: в книге copy(arg, arg+sz, elem) - arg не итератор (для vector не компилируется);
    //       здесь copy(arg.elem, arg.elem+arg.sz, elem); по заданию - uninitialized_copy.
    vector(const vector& arg) : vector_base<T, A>(A(), arg.sz)
    {
        std::uninitialized_copy(arg.elem, arg.elem + arg.sz, this->elem);
    }

    // Перемещающий конструктор (18.3.4)
    // TODO: в книге в классе объявлен как vector(const vector&&) (раздел 19.2.6, 19.3.1),
    //       в 18.3.4 - vector(vector&&); тело - копирование sz и elem и обнуление a.
    //       При наследовании от vector_base нужно сначала освободить память,
    //       выделенную базовым классом.
    vector(vector&& a) : vector_base<T, A>(A(), 0)
    {
        this->alloc.deallocate(this->elem, this->space);
        this->sz = a.sz;
        this->elem = a.elem;
        this->space = a.space;
        a.sz = 0;
        a.elem = nullptr;
        a.space = 0;
    }

    // Копирующее присваивание (19.2.5)
    // TODO: в книге new T / присваивание элементов в память за пределами sz,
    //       а не alloc.allocate/construct/destroy.
    vector& operator=(const vector& a)
    {
        if (this == &a) return *this;               // самоприсваивание

        if (a.sz <= this->space) {                  // памяти достаточно
            for (int i = 0; i < a.sz; ++i)
                this->elem[i] = a.elem[i];
            this->sz = a.sz;
            return *this;
        }

        T* p = this->alloc.allocate(a.sz);          // выделяем новую память
        for (int i = 0; i < a.sz; ++i)
            this->alloc.construct(&p[i], a.elem[i]);
        for (int i = 0; i < this->sz; ++i)
            this->alloc.destroy(&this->elem[i]);
        this->alloc.deallocate(this->elem, this->space);
        this->space = this->sz = a.sz;
        this->elem = p;
        return *this;
    }

    // Перемещающее присваивание (18.3.4)
    // TODO: в книге delete [] elem; здесь через alloc (деструкторы + deallocate).
    vector& operator=(vector&& a)
    {
        for (int i = 0; i < this->sz; ++i)
            this->alloc.destroy(&this->elem[i]);
        this->alloc.deallocate(this->elem, this->space);
        this->elem = a.elem;
        this->sz = a.sz;
        this->space = a.space;
        a.elem = nullptr;
        a.sz = 0;
        a.space = 0;
        return *this;
    }

    // Деструктор
    // TODO: в книге ~vector() { delete [] elem; }; для vector_base-варианта
    //       деструктор класса должен уничтожить элементы, а память освободит vector_base.
    ~vector()
    {
        for (int i = 0; i < this->sz; ++i)
            this->alloc.destroy(&this->elem[i]);
    }

    // Доступ к элементам (18.5, 19.3.1)
    T& operator[](int n) { return this->elem[n]; }
    const T& operator[](int n) const { return this->elem[n]; }

    // Доступ с проверкой диапазона (19.4)
    // TODO: в книге out_of_range - собственная пустая структура; здесь std::out_of_range.
    T& at(int n)
    {
        if (n < 0 || this->sz <= n) throw std::out_of_range("vector::at");
        return this->elem[n];
    }
    const T& at(int n) const
    {
        if (n < 0 || this->sz <= n) throw std::out_of_range("vector::at");
        return this->elem[n];
    }

    int size() const { return this->sz; }
    int capacity() const { return this->space; }

    void resize(int newsize, T val = T());
    void push_back(const T& val);
    void reserve(int newalloc);
};

// reserve (19.5.6)
// TODO: в книге uninitialized_copy(b.elem, &b.elem[this->sz], this->elem) - источник и
//       приёмник перепутаны (копирует из новой памяти в старую);
//       swap<vector_base<T,A>>(*this, b) делает поверхностное копирование vector_base
//       (двойное освобождение памяти в деструкторе).
template<typename T, typename A>
void vector<T, A>::reserve(int newalloc)
{
    if (newalloc <= this->space) return;             // размер не уменьшается
    vector_base<T, A> b(this->alloc, newalloc);      // выделяем новую память
    std::uninitialized_copy(b.elem, &b.elem[this->sz], this->elem);   // копируем
    for (int i = 0; i < this->sz; ++i)
        this->alloc.destroy(&this->elem[i]);         // удаляем старые объекты
    std::swap<vector_base<T, A>>(*this, b);          // обмениваем представления
}

// resize (19.3.7)
template<typename T, typename A>
void vector<T, A>::resize(int newsize, T val)
{
    reserve(newsize);
    for (int i = this->sz; i < newsize; ++i)
        this->alloc.construct(&this->elem[i], val);  // создаём
    for (int i = newsize; i < this->sz; ++i)
        this->alloc.destroy(&this->elem[i]);         // уничтожаем
    this->sz = newsize;
}

// push_back (19.3.7)
template<typename T, typename A>
void vector<T, A>::push_back(const T& val)
{
    if (this->space == 0) reserve(8);                // начинаем с 8 элементов
    else if (this->sz == this->space)
        reserve(2 * this->space);                    // выделяем больше памяти
    this->alloc.construct(&this->elem[this->sz], val);   // добавляем в конец значение val
    ++this->sz;                                      // увеличиваем размер
}

#endif