#include <bits/stdc++.h>
using namespace std;

struct CacheLine{
	bool valid = false;
	bool dirty = false;
	uint32_t tag = 0;
	vector<uint8_t> data;
	CacheLine(uint32_t blockSize) : data(blockSize, 0) {}
};

class DirectMappedCache{
private:

	vector<CacheLine> cache;
	map<uint32_t, uint8_t> mainMemory;
	
	uint32_t cacheSize, blockSize, numLines;
	uint32_t tagBits, indexBits, offsetBits;
	
	uint32_t getIndex(uint32_t address){
		return (address >> offsetBits) & ((1 << indexBits) - 1);
	}
	
	uint32_t getOffset(int address){
		return address & ((1 << offsetBits) - 1);
	}
	
	uint32_t getTag(uint32_t address){
		return address >> (offsetBits + indexBits);
	}
	
	void fetchFromMemory(uint32_t address){
		uint32_t index = getIndex(address);
		uint32_t offset = getOffset(address);
		uint32_t blockBaseAddress = address - offset;
		
		for(uint32_t i = 0; i < blockSize; i++)
			cache[index].data[i] = mainMemory[blockBaseAddress + i];
		
		cache[index].valid = true;
		cache[index].dirty = false;
		cache[index].tag = getTag(address);
	}
	
	void writeToMemory(uint32_t address){
		uint32_t index = getIndex(address);
		if(cache[index].valid == true && cache[index].dirty == true){
			uint32_t blockBaseAddress = address & ~(blockSize - 1);
			for(uint32_t i = 0; i < blockSize; i++)
				mainMemory[blockBaseAddress + i] = cache[index].data[i];
			cache[index].dirty = false;
		}
	}


public:

	DirectMappedCache(uint32_t cacheSize, uint32_t blockSize) : cacheSize(cacheSize), blockSize(blockSize){
		numLines = cacheSize / blockSize;
		
		indexBits = log2(cacheSize);
		offsetBits = log2(blockSize);
		tagBits = 32 - indexBits - offsetBits;
		
		for(uint32_t i = 0; i < numLines; i++)
			cache.emplace_back(blockSize);
	}
	
	uint32_t read(uint32_t address){
		uint32_t index = getIndex(address);
		uint32_t offset = getOffset(address);
		uint32_t tag = getTag(address);
		
		if(cache[index].valid == true && cache[index].tag == tag){
			uint32_t data = cache[index].data[offset];
			cout << "HIT\n";
			return data;
		}
		
		cout << "Miss\n" << "Fetching from memory\n";
		
		writeToMemory(address);
		fetchFromMemory(address);
		
		return cache[index].data[offset];
	}
	
	void write(uint32_t address, uint8_t value){
		uint32_t index = getIndex(address);
		uint32_t blockBaseAddress = address & ~(blockSize - 1);
		uint32_t offset = getOffset(address);
		uint32_t tag = getTag(address);
		
		if(cache[index].valid == true && cache[index].tag == tag){
			cout << "Hit\n";
		}else{
			cout << "Miss\n";
			writeToMemory(address);
			fetchFromMemory(address);
		}
		cache[index].data[offset] = value;
		cache[index].dirty = true;
	}
};
int main(){
    //1024 cache size, 16 block size, 64 number lines
    DirectMappedCache cache(1024, 16);
    cout << "Data Read: " << cache.read(0x00000010) << "\n";
    cache.write(0x00000010, 20);
    cout << "Data Read: " << cache.read(0x00000100) << "\n";
    cout << "Data Read: " << cache.read(0x00000010) << "\n";
}