#include <merge.h>
#include <stdio.h>
#include <stdbool.h>

bool isValidRecord(Record* record) {
    return record->id != 0 || record->name[0] != '\0' || record->surname[0] != '\0';
}

void merge(int input_FileDesc, int chunkSize, int bWay, int output_FileDesc) {
    CHUNK_Iterator chunkIterator = CHUNK_CreateIterator(input_FileDesc, chunkSize);
    CHUNK chunks[bWay];
    Record records[bWay];
    bool hasMoreRecords[bWay];
    CHUNK_RecordIterator recordIterators[bWay];
    int i, activeChunks;

    while (true) {
        activeChunks = 0;

        // Initialize chunk iterators and get the next bWay chunks
        for (i = 0; i < bWay; i++) {
            if (CHUNK_GetNext(&chunkIterator, &chunks[i]) == 0) {
                recordIterators[i] = CHUNK_CreateRecordIterator(&chunks[i]);
                hasMoreRecords[i] = (CHUNK_GetNextRecord(&recordIterators[i], &records[i]) == 0);
                activeChunks++;
            } else {
                hasMoreRecords[i] = false;
            }
        }

        if (activeChunks == 0) {
            break; // No more chunks to process
        }

        // Merge records from all active chunks
        while (activeChunks > 0) {
            int minIndex = -1;
            for (i = 0; i < bWay; i++) {
                if (hasMoreRecords[i] && isValidRecord(&records[i])) {
                    if (minIndex == -1 || shouldSwap(&records[minIndex], &records[i])) {
                        minIndex = i;
                    }
                }
            }

            if (minIndex == -1) {
                break; // No more records to merge
            }

            // Write the smallest valid record to the output file
            HP_InsertEntry(output_FileDesc, records[minIndex]);

            // Get the next record from the chunk that provided the smallest record
            if (CHUNK_GetNextRecord(&recordIterators[minIndex], &records[minIndex]) != 0) {
                hasMoreRecords[minIndex] = false;
                activeChunks--;
            }
        }
    }
}