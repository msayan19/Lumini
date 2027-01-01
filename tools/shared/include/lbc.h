/*
 * Description : LBC (Lumini Byte Code) File Format & Loader Definitions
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

#pragma once

#include <stdint.h>
#include <stdio.h>

#include "abi.h"
#include "isa.h"

/* ==========================================================================
 * Version Constants
 * ========================================================================== */

#define LBC_VERSION_MAJOR 0
#define LBC_VERSION_MINOR 1

/* ==========================================================================
 * Types & Status Codes
 * ========================================================================== */

/**
 * @brief In-memory representation of a loaded LBC bytecode module.
 *
 * Owns or references the parsed binary header and section buffers for the
 * lifetime of the open handle until `lbc_close_file()` is called.
 */
typedef struct {
    bytecode_header_t header;        /* Parsed binary format header */
    const instruction_t *program;  /* Executable instruction stream */
    const uint8_t *rodata;         /* Read-only initialized constant data */
    const uint8_t *data;           /* Read-write initialized mutable data */

    // File Pointer
    FILE* fp;
} lbc_file;

/**
 * @brief Status and error codes returned by LBC loader and validation routines.
 */
typedef enum {
    LBC_SCODE_BAD_ARGUMENT 			= -1,		/* BAD arguments passed to functions. example: nullptr to a filepath/name */
    /* File I/O status codes */					
    LBC_SCODE_FILE_OPEN_SUCCESS 	= 0, 		/* File opened and validated successfully */
    LBC_SCODE_FILE_NOT_FOUND		= 1,        /* Target file does not exist */
    LBC_SCODE_FILE_ACCESS_DENIED	= 2, 		/* Insufficient permissions to read file */
    LBC_SCODE_FILE_CLOSED			= 3,        /* File handle is closed or uninitialized */

    /* Format and bytecode verification codes */
    LBC_SCODE_INVALID_FILE_FORMAT	= 4,   		/* structure does not match LBC */
    LBC_SCODE_BAD_FILE				= 5,		/* Violates layout, header rules, alignment, size, or bounds rules */
    LBC_SCODE_BAD_PROGRAM			= 6			/* Invalid opcodes, bad offsets, or unsafe runtime state */
} LBC_SCODE;

/* ==========================================================================
 * Lifecycle & Section Access API
 * ========================================================================== */

/**
 * @brief Opens, validates, and loads an LBC bytecode file into `f`.
 *
 * Performs:
 *   1. Existence, file-type, size, and read-permission checks.
 *   2. Binary header and section payload validation.
 *   3. Extraction of `program`, `rodata`, and `data` views.
 *
 * @param f        Destination `lbc_file` structure to populate.
 * @param filepath Path to the LBC binary on disk.
 * @return Status code (`LBC_SCODE` value cast to `int`).
 */
int lbc_open_file(lbc_file *f, const char *filepath);

/**
 * @brief Releases resources and resets `f` after `lbc_open_file()`.
 *
 * @param f Handle to close; safe to pass `NULL` / `nullptr`
 */
void lbc_close_file(lbc_file *f);

/**
 * @brief Borrows a read-only pointer to the constant (`rodata`) section.
 *
 * Lifetime is tied to `f`; do not free or outlive `lbc_close_file()`.
 */
const uint8_t *lbc_get_rodata(const lbc_file *f);

/**
 * @brief Borrows a pointer to the initialized mutable (`data`) section.
 *
 * Lifetime is tied to `f`; do not free or outlive `lbc_close_file()`.
 */
const uint8_t *lbc_get_data(const lbc_file *f);

/**
 * @brief Borrows a pointer to the instruction (`program`) byte buffer.
 *
 * Lifetime is tied to `f`; do not free or outlive `lbc_close_file()`.
 */
const instruction_t *lbc_get_program(const lbc_file *f);

/* ==========================================================================
 * Helper Functions
 * ========================================================================== */

/**
 * @brief Checks & verifies a Bytecode file's header
 * @return `true` if valid. `false` if invalid */

bool lbc_verify_header(const bytecode_header_t *header);