#ifndef _SERIALIZER_H
#define _SERIALIZER_H

#include <iostream>
#include <ostream>
#include <istream>

using namespace std;

template<typename T>
class Serializer{
public:
	static void serialize(ostream& output, const T& value){
		value.serialize(output);
	}
	
	static T deserialize(istream& input){
		return T::deserialize(input);
	}
};

#endif