#ifndef TXMLSERIALIZATIONDELEGATES_HPP
#define TXMLSERIALIZATIONDELEGATES_HPP

#include "StdString.h"
#include "StdIDString.hpp"

inline void XML_SerializationDelegate(TString& output, bool data) { output = data ? "true" : "false"; }
inline void XML_SerializationDelegate(TString& output, unsigned char data) { output.Set("%u", data); }
inline void XML_SerializationDelegate(TString& output, int data) { output.Set("%d", data); }
inline void XML_SerializationDelegate(TString& output, unsigned int data) { output.Set("%u", data); }
inline void XML_SerializationDelegate(TString& output, short data) { output.Set("%d", data); }
inline void XML_SerializationDelegate(TString& output, unsigned short data) { output.Set("%u", data); }
inline void XML_SerializationDelegate(TString& output, float data) { output.Set("%f", data); }
inline void XML_SerializationDelegate(TString& output, const TString& data) { output = data; }

template <class T>
void GetIntValue(T& data, const TString& input)
{
	if (StrNICmp(input.GetBufPtr(), "true", 4) == 0)
		data = 1;
	else if (StrNICmp(input.GetBufPtr(), "false", 5) == 0)
		data = 0;
	else
		data = static_cast<T>(input.ToInt());
}

inline void XML_DeserializationDelegate(bool& output, const TString& input)
{
	output = StrICmp(input.GetBufPtr(), "true") == 0 || StrICmp(input.GetBufPtr(), "1") == 0;
}

inline void XML_DeserializationDelegate(unsigned char& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(short& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(unsigned short& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(int& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(unsigned int& output, const TString& input) { GetIntValue(output, input); }
inline void XML_DeserializationDelegate(float& output, const TString& input) { output = input.ToFloat(); }
inline void XML_DeserializationDelegate(TString& output, const TString& input) { output = input; }

inline void XML_SerializationDelegate(TString& output, const TIDString& data) { output = data.ToString(); }
inline void XML_DeserializationDelegate(TIDString& output, const TString& input) { output = TIDString(input); }

#endif
