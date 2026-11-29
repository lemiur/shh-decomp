#ifndef STDAUDIOARRAY_H
#define STDAUDIOARRAY_H

template <class T> struct TArray;

namespace StdAudio
{
template <class T>
class StdAudioArray
{
public:
	StdAudioArray()
	{
		m_pData = 0;
		m_nActualLength = 0;
		m_nAllocatedLength = 0;
	}
	~StdAudioArray() { Destroy(); }
	const T& operator[](unsigned int i) const;
	T& operator[](unsigned int i);
	T At(unsigned int i);
	T* Begin() const;
	T* Begin();
	T* End() const;
	T* End();
	bool Contains(T itemToCheck);
	unsigned int Length() const;
	void Add(T itemToInsert);
	T* Insert(T* pos, const T& item);
	void Erase(T* first, T* last);
	bool RemoveItem(T itemToRemove);
	void QuickSort();
	void Clear();
	void Reserve(unsigned int nNewSize);
	void ToTArray(TArray<T>& otherArray);
	void FromTArray(TArray<T>& otherArray);

protected:
	T* m_pData;
	unsigned int m_nActualLength;
	unsigned int m_nAllocatedLength;
	void Destroy();
	void QuickSort_Recurse(unsigned int start, unsigned int end);
};
}

#endif
