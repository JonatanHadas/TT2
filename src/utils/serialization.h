#ifndef _SERIALIZATION_H
#define _SERIALIZATION_H

#include "serializer.h"

#include <iostream>
#include <ostream>
#include <istream>
#include <optional>
#include <vector>
#include <set>
#include <array>

using namespace std;

template<typename T>
void serialize_value(ostream& output, T value){
	Serializer<T>::serialize(output, value);
}

template<typename T>
T deserialize_value(istream& input){
	return Serializer<T>::deserialize(input);
}

template<typename T, int size>
void serialize_int(ostream& output, T value){
	char data[size];
	for(unsigned int i = 0; i < size; i++){
		data[i] = (value >> (i << 3)) & 0xff;
	}
	output.write(data, size);
}

template<typename T, int size>
T deserialize_int(istream& input){
	char data[size];
	input.read(data, size);
	
	T result = 0;
	for(unsigned int i = 0; i < size; i++){
		result |= ((unsigned char)data[i]) << (i << 3);
	}
	return result;
}


template<>
class Serializer<int>{
public:
	static void serialize(ostream& output, int value) { serialize_int<int, 4>(output, value); }
	static int deserialize(istream& input) { return deserialize_int<int, 4>(input); }
};
template<>
class Serializer<unsigned int>{
public:
	static void serialize(ostream& output, unsigned int value) { serialize_int<unsigned int, 4>(output, value); }
	unsigned static int deserialize(istream& input) { return deserialize_int<unsigned int, 4>(input); }
};
template<>
class Serializer<char>{
public:
	static void serialize(ostream& output, char value) { serialize_int<char, 1>(output, value); }
	static char deserialize(istream& input) { return deserialize_int<char, 1>(input); }
};
template<>
class Serializer<unsigned char>{
public:
	static void serialize(ostream& output, unsigned char value) { serialize_int<unsigned char, 1>(output, value); }
	unsigned static char deserialize(istream& input) { return deserialize_int<unsigned char, 1>(input); }
};
template<>
class Serializer<bool>{
public:
	static void serialize(ostream& output, bool value) { serialize_int<bool, 1>(output, value); }
	static bool deserialize(istream& input) { return deserialize_int<bool, 1>(input); }
};

template<typename T>
class Serializer<optional<T>>{
public:
    static void serialize(ostream& output, const optional<T>& value){
        if(value){
            serialize_value(output, true);
            serialize_value(output, *value);
        }
        else{
            serialize_value(output, false);
        }
    }
    
    static optional<T> deserialize(istream& input) {
        if(deserialize_value<bool>(input)){
            return make_optional<T>(deserialize_value<T>(input));
        }
        else{
            return nullopt;
        }
    }
};

template<typename T>
class Serializer<vector<T>>{
public:
	static void serialize(ostream& output, const vector<T>& value){
		unsigned int length = value.size();
		serialize_value(output, length);
		
		for(T element: value){
			serialize_value(output, element);
		}
	}

	static vector<T> deserialize(istream& input){
		vector<T> result;
		
		auto size  = deserialize_value<unsigned int>(input);
		for(unsigned int i = 0; i < size; i++){
			result.push_back(deserialize_value<T>(input));
		}
		
		return result;
	}
};

template<typename T>
class Serializer<set<T>>{
public:
	static void serialize(ostream& output, const set<T>& value){
		unsigned int length = value.size();
		serialize_value(output, length);
		
		for(T element: value){
			serialize_value(output, element);
		}
	}

	static set<T> deserialize(istream& input){
		set<T> result;
		
		auto size  = deserialize_value<unsigned int>(input);
		for(unsigned int i = 0; i < size; i++){
			result.insert(deserialize_value<T>(input));
		}
		
		return result;
	}
};

template<>
class Serializer<string>{
public:
	static void serialize(ostream& output, const string& value){
		unsigned int length = value.size();
		serialize_value(output, length);
		output.write(value.data(), length);
	}

	static string deserialize(istream& input){
		auto length  = deserialize_value<unsigned int>(input);
		
		string result(length, '\0');
		input.read(&result[0], length);
		
		return result;
	}
};

void serialize_flags(
	ostream& output,
	bool flag1 = false,
	bool flag2 = false,
	bool flag3 = false,
	bool flag4 = false,
	bool flag5 = false,
	bool flag6 = false,
	bool flag7 = false,
	bool flag8 = false
);

template<int N>
array<bool, N> deserialize_flags(istream& input){
	auto mask = deserialize_value<unsigned char>(input);
	array<bool, N> result;
	for(int i = 0; i < N; i++) result[i] = mask & (1 << i);
	return result;
}

#endif
