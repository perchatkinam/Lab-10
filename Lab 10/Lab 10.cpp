#include <iostream>
#include <cstddef>
#include <cstring>
#include <algorithm>
#include <windows.h>

const size_t MAX_VALUE = 17;
const size_t VALUE_COUNT = MAX_VALUE + 1;
//указатель на массив, количество эл-тов, указатель на массив байтов
void pack(const int* arr, size_t n, unsigned char* packed) { 
	size_t counts[VALUE_COUNT] = { 0 }; //массив из 18 нулей
	for (size_t i = 0; i < n; ++i) {
		int val = arr[i]; // берём i-й элемент массива и записываем его в переменную val
		if (val < 0 || val > MAX_VALUE) {
			std::cout << "Ошибка: значение " << val << " вне диапазона [0, " << MAX_VALUE << "]\n";
			return;
		}
		counts[val]++; //счетчик +1
	}
	// после цикла в counts лежат частоты каждого числа
	unsigned char* ptr = packed; // указатель ptr на текущее место памяти (начало области packed)
	memcpy(ptr, &n, sizeof(n)); //копирует заданное кол-во байт из одной области в другую
	// копирует значение n в место на которое указывает ptr (&n - адрес n, sizeof(n) - сколько байт занимает)
	ptr += sizeof(n); // сдвигает указатель вперёд на столько байт, сколько записано
	memcpy(ptr, counts, sizeof(counts)); // копирует counts в память
}
// в packed лежат сначала длина массива, потом 18 чисел - счетчиков

//packed - указатель на упакованные данные, arr - указатель на массив, n - кол-во эл-тов
void unpack(const unsigned char* packed, int* arr, size_t n) {
	size_t stored_n; // переменная с сохраненной длиной
	const unsigned char* ptr = packed; //указатель на начало упакованных данных
	memcpy(&stored_n, ptr, sizeof(stored_n)); // копирут из памяти по адресу ptr первые sizeof(stored_n) байт в stored_n
	//stored_n содержит исходное кол-во эл-тов
	ptr += sizeof(stored_n); // сдвиг указателя на прочитанную длину
	if (stored_n != n) {
		std::cout << "Ошибка: ожидалось " << n << " элементов" << std::endl;
		return;
	}
	size_t counts[VALUE_COUNT]; // массив для 18 счетчиков 
	memcpy(counts, ptr, sizeof(counts)); // копирует из памяти по адресу ptr весь массив счетчиков в counts
	size_t idx = 0; // индекс для заполнения arr
	for (int val = 0; val < static_cast<int>(VALUE_COUNT); ++val) {//проходит по всем возможным значениям от 1 до 17
		for (size_t cnt = 0; cnt < counts[val]; ++cnt) { // для каждого val смотрим, сколко раз оно встречалось
		// повторяется столько раз, сколько нужно вставить это число
		arr[idx++] = val; //вставка числа val на позицию idx и увеличения idx на 1
		} // arr заполнен точно так же, как исходный массив
	}
}
int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	const size_t N = 10; //размер массива
	int source[N];
	for (int i = 0; i < N; i++) {
		std::cin >> source[i];
	}
	std::sort(source, source + N);
	unsigned char packed[sizeof(size_t) * (1 + VALUE_COUNT)]; // массив packed под длину и 18 счетчиков
	pack(source, N, packed); 

	int restored[N]; //массив для восстановленных чисел
	unpack(packed, restored, N); 

	for (size_t i = 0; i < N; ++i) 
		std::cout << restored[i] << ' ';
	
	std::cout << std::endl;

	return 0;

}
