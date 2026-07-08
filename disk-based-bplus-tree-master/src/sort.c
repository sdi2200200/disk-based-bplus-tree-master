#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bf.h"
#include "hp_file.h"
#include "record.h"
#include "sort.h"
#include "merge.h"
#include "chunk.h"

bool shouldSwap(Record* rec1,Record* rec2){
    int nameComparison = strcmp(rec1->name, rec2->name);
    if (nameComparison < 0) {
        return false;
    } else if (nameComparison > 0) {
        return true;
    } else {
        // If names are the same, compare surnames
        int surnameComparison = strcmp(rec1->surname, rec2->surname);
        return surnameComparison > 0;
    }
}

void sort_FileInChunks(int file_desc, int numBlocksInChunk){
    CHUNK_Iterator iterator = CHUNK_CreateIterator(file_desc, numBlocksInChunk);
    CHUNK chunk;
    
    while (CHUNK_GetNext(&iterator, &chunk) == 0) {
        sort_Chunk(&chunk);
    }

}

void sort_Chunk(CHUNK* chunk){
    int numRecords = chunk->recordsInChunk;
    Record* records = malloc(numRecords * sizeof(Record));
    
    // Retrieve all records from the chunk
    for (int i = 0; i < numRecords; i++) {
        CHUNK_GetIthRecordInChunk(chunk, i, &records[i]);
    }
    
    // Simple bubble sort for demonstration purposes
    for (int i = 0; i < numRecords - 1; i++) {
        for (int j = 0; j < numRecords - i - 1; j++) {
            if (shouldSwap(&records[j], &records[j + 1])) {
                Record temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
    
    // Update the chunk with the sorted records
    for (int i = 0; i < numRecords; i++) {
        CHUNK_UpdateIthRecord(chunk, i, records[i]);
    }
    
    free(records);
}