//#pragma once
//struct Vector3 {
//public:
//
//	float x;
//	float y;
//	float z;
//
//	inline Vector3() : x(0), y(0), z(0) {}
//	inline Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
//
//};
#pragma once
#include  <chrono>
#include <iostream>

inline void timer(int ms) {
	auto start_time = std::chrono::high_resolution_clock::now();
	auto end_time = start_time + std::chrono::milliseconds(ms);

	while (std::chrono::high_resolution_clock::now() < end_time) {}

	std::cout << "time wait for " << ms << " finished \n";
}