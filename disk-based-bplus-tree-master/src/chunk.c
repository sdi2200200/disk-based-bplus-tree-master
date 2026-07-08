#include <merge.h>
#include <stdio.h>
#include "chunk.h"
#include <string.h>


CHUNK_Iterator CHUNK_CreateIterator(int fileDesc, int blocksInChunk){
    CHUNK_Iterator iterator;
    iterator.file_desc = fileDesc;
    iterator.current = 1; // Assuming block 0 is metadata, start from block 1
    iterator.lastBlocksID = HP_GetIdOfLastBlock(fileDesc);
    iterator.blocksInChunk = blocksInChunk;
    return iterator;
    
}

int CHUNK_GetNext(CHUNK_Iterator *iterator,CHUNK* chunk){
    
    if (iterator->current > iterator->lastBlocksID) {
        return -1; // No more chunks
    }

    if (iterator->current + iterator->blocksInChunk - 1 > iterator->lastBlocksID) {
        chunk->file_desc = iterator->file_desc;
        chunk->from_BlockId = iterator->current;
        
        chunk->to_BlockId = iterator->lastBlocksID;
        
        chunk->blocksInChunk = iterator->lastBlocksID - iterator->current + 1;
    }else {
        chunk->file_desc = iterator->file_desc;
        chunk->from_BlockId = iterator->current;

        
        chunk->to_BlockId = iterator->current + iterator->blocksInChunk - 1;
        
        chunk->blocksInChunk = iterator->blocksInChunk;
    }

    

    chunk->recordsInChunk = 0;
    for (int blockId = chunk->from_BlockId; blockId <= chunk->to_BlockId; blockId++) {
        BF_Block* block;
        BF_Block_Init(&block);
        CALL_BF(BF_GetBlock(chunk->file_desc, blockId, block));
        char* data = BF_Block_GetData(block);
        int i;
        for (i = 0; i < BF_BLOCK_SIZE-sizeof(Record); i += sizeof(Record)) {
            Record* record = (Record*)(data + i);
            if (record->id == 0 && record->name[0] == '\0') {
                break; // End of records
            }
            
            chunk->recordsInChunk++;
        }
        
        CALL_BF(BF_UnpinBlock(block));
        BF_Block_Destroy(&block);
    }

    iterator->current += iterator->blocksInChunk;

    return 0; // Success

}

int CHUNK_GetIthRecordInChunk(CHUNK* chunk,  int i, Record* record){
    int recordsPerBlock = BF_BLOCK_SIZE / sizeof(Record);
    int blockOffset = i / recordsPerBlock;
    int recordOffset = i % recordsPerBlock;

    int blockId = chunk->from_BlockId + blockOffset;

    // Read the block
    BF_Block* block;
    BF_Block_Init(&block);
    CALL_BF(BF_GetBlock(chunk->file_desc, blockId, block));
    char* data = BF_Block_GetData(block);

    // Retrieve the record at the specified index
    memcpy(record, data + recordOffset * sizeof(Record), sizeof(Record));

    // Unpin the block
    CALL_BF(BF_UnpinBlock(block));
    BF_Block_Destroy(&block);

    return 0; // Success
}

int CHUNK_UpdateIthRecord(CHUNK* chunk,  int i, Record record){
    int recordsPerBlock = BF_BLOCK_SIZE / sizeof(Record);
    int blockOffset = i / recordsPerBlock;
    int recordOffset = i % recordsPerBlock;

    int blockId = chunk->from_BlockId + blockOffset;

    // Read the block
    BF_Block* block;
    BF_Block_Init(&block);
    CALL_BF(BF_GetBlock(chunk->file_desc, blockId, block));
    char* data = BF_Block_GetData(block);

    // Update the record at the specified index
    memcpy(data + recordOffset * sizeof(Record), &record, sizeof(Record));

    // Mark the block as dirty and unpin it
    BF_Block_SetDirty(block);
    CALL_BF(BF_UnpinBlock(block));
    BF_Block_Destroy(&block);

    return 0; // Success
}

void CHUNK_Print(CHUNK chunk){
    Record record;
    for (int i = 0; i < chunk.recordsInChunk; i++) {
        CHUNK_GetIthRecordInChunk(&chunk, i, &record);
        printf("Record %d: ID=%d, Name=%s, Surname=%s, City=%s\n", i, record.id, record.name, record.surname, record.city);
    }
}


CHUNK_RecordIterator CHUNK_CreateRecordIterator(CHUNK *chunk){
    CHUNK_RecordIterator iterator;
    iterator.chunk = *chunk;
    iterator.currentBlockId = chunk->from_BlockId;
    iterator.cursor = 0;
    return iterator;
}

int CHUNK_GetNextRecord(CHUNK_RecordIterator *iterator,Record* record){
    int recordsPerBlock = BF_BLOCK_SIZE / sizeof(Record);

    // Check if we need to move to the next block
    if (iterator->cursor >= recordsPerBlock) {
        iterator->cursor = 0;
        iterator->currentBlockId++;
    }

    // Check if we have reached the end of the chunk
    if (iterator->currentBlockId > iterator->chunk.to_BlockId) {
        return -1; // No more records
    }

    // Read the block
    BF_Block* block;
    BF_Block_Init(&block);
    CALL_BF(BF_GetBlock(iterator->chunk.file_desc, iterator->currentBlockId, block));
    char* data = BF_Block_GetData(block);

    // Retrieve the record at the current cursor position
    memcpy(record, data + iterator->cursor * sizeof(Record), sizeof(Record));

    // Move the cursor to the next record
    iterator->cursor++;

    // Unpin the block
    CALL_BF(BF_UnpinBlock(block));
    BF_Block_Destroy(&block);

    return 0; // Success
}
