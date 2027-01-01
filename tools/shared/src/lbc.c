/*
 * Description : LBC (Lumini Byte Code) File Format & Loader Implementation
 * Version     : 0.1
 * Language    : GNU C23
 * Author      : Sayan Malik (https://www.github.com/msayan19)
 *
 * NOTICE:
 *
 * Copyright 2026 Sayan Malik
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "../include/lbc.h"
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

int lbc_open_file(lbc_file *f, const char *filepath) {
    // 1. check filepath
    if(filepath == nullptr) {
        return (int)LBC_SCODE_BAD_ARGUMENT;
    }
    // 2. try to open file
    f->fp = fopen(filepath,"r");

    // 3. handle error
    if(f->fp == nullptr) {
        // handle 'file not found'
        if (errno == ENOENT) {
            return (int)LBC_SCODE_FILE_NOT_FOUND;
        }
        // handle 'file access denied'
        if (errno == EACCES) {
            return (int)LBC_SCODE_FILE_ACCESS_DENIED;
        }
    }
    // 4. check file size
    int fd = fileno(f->fp);
    struct stat st;
    fstat(fd,&st);

    if((size_t)st.st_size > (size_t)ABI_FILE_MAX_SIZE) {
        return (int)LBC_SCODE_BAD_FILE;
    }
    

    // 5. read & verify file header
    fread(&f->header,ABI_HEADER_SIZE,1,f->fp);
    if(!lbc_verify_header(&f->header)) {
        return (int)LBC_SCODE_BAD_FILE;
    }

    // 6. check for enough data
    if((size_t)st.st_size < ( (size_t)ABI_HEADER_SIZE 
    + (size_t)f->header.rodata_size
    + ((size_t)f->header.instruction_count*sizeof(instruction_t))
    + (size_t)f->header.data_size )) {
        return (int)LBC_SCODE_BAD_FILE;
    }

    // 7. load
    fread(&f->program,sizeof(instruction_t),f->header.instruction_count,f->fp);
    fread(&f->data,1,f->header.data_size,f->fp);
    fread(&f->rodata,1,f->header.rodata_size,f->fp);

    return (int)LBC_SCODE_FILE_OPEN_SUCCESS;
}

void lbc_close_file(lbc_file *f) {
    if(f != nullptr) {
        free(f);
    }
    return;
}


const uint8_t *lbc_get_rodata(const lbc_file *f) {
    if(f == nullptr || f->rodata == nullptr) {return nullptr;}
    return f->rodata;
}
const uint8_t *lbc_get_data(const lbc_file *f) {
    if(f == nullptr || f->data == nullptr) {return nullptr;}
    return f->data;
}
const instruction_t *lbc_get_program(const lbc_file *f) {
    if(f == nullptr || f->program == nullptr) {return nullptr;}
    return f->program;
}

bool lbc_verify_header(const bytecode_header_t *header) {
    // compare `header->identifier` against `ABI_FILE_IDENTIFIER`
    if(memcmp(header->identifier,ABI_FILE_IDENTIFIER,ABI_FILE_IDENTIFIER_SIZE) != 0) {
        return  false;  // wrong file format
    }

    // check program size
    if(header->instruction_count < 1) {return false; /* 0 instructions */   }

    // check entry point
    if(header->entry_point > header->instruction_count) {return false; /* prevent failure */ }

    // check total file size
    if((((size_t)header->instruction_count*sizeof(instruction_t))
    + (size_t)header->data_size
    + (size_t)header->rodata_size
    + (size_t)ABI_HEADER_SIZE
    ) > ABI_FILE_MAX_SIZE) {
        return false;
    }

    return true;
}