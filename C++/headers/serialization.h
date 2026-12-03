#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdint>
#include <cstring>
using namespace std;

template<class T> void WriteBinary(ostream& out, T value) {
	char bytes[sizeof(T)];
	memcpy(bytes, &value, sizeof(T));
	out.write(bytes, sizeof(T));
	if (!out) throw runtime_error("write error");
}
template<class T> T ReadBinary(istream& in) {
	T value{};
	char bytes[sizeof(T)];
	if (!in.read(bytes, sizeof(T))) throw runtime_error("read error");
	memcpy(&value, bytes, sizeof(T));
	return value;
}
inline int ReadCount(istream& in) {
	int n = ReadBinary<int>(in);
	if (n < 0 || n > 1000000) throw runtime_error("invalid count");
	return n;
}
inline void WriteString(ostream& out, const string& value) {
	if (value.size() > 1000000) throw runtime_error("string too long");
	int size = value.size();
	WriteBinary(out, size);
	out.write(value.data(), value.size());
	if (!out) throw runtime_error("write error");
}
inline string ReadString(istream& in) {
	string value(ReadCount(in), '\0');
	if (!in.read(value.data(), value.size())) throw runtime_error("read error");
	return value;
}
