/*
 * Copyright regify
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#ifndef REGIFY_UTIL_STRINGCACHE_H
#define REGIFY_UTIL_STRINGCACHE_H
/* Only need to export C interface if used by C++ source code */
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */
/**
 * \defgroup stringcache String Cache Functions
 * \brief This section contains functions for lazy storing static heaped strings.
 *
 * @{
 */

/**
 * \brief Declares given static variable and allow thread safe lazy storing of string.
 *
 * The actual storing is done between this and \ref ruScEnd.
 * @param var name of the variable to be declared
 */
#define ruScStart(var) static alloc_chars var = NULL; \
    if(!(var)) { \
        if (ruScLock()) { \
            if(!(var)) {

/**
 * \brief End string cache declaration.
 *
 * @param var same variable name as the one used in \ref ruScStart.
 */
#define ruScEnd(var) \
                ruDbgLogf("Storing string key: 0x%x  val: '%s'", &(var), (var)); \
                ruScStore(&(var), __FILE__, __func__, __LINE__); \
            } \
            ruScUnlock(); \
        } \
    }

/**
 * \brief Register string cache for process wide usage.
 *
 * Must only be called at least once per process but may be called multiple times.
 * Each call must be accompanied by the \ref ruScRelease call.
 * The first call is not thread safe.
 */
RUAPI void ruScClaim(void);

/**
 * \brief Release \ref ruScClaim call.
 *
 * Must be called for every prior \ref ruScClaim call.
 * The last call is not thread safe.
 */
RUAPI void ruScRelease(void);

/**
 * \brief Lock string cache for thread safe usage.
 * This is for usage by the \ref ruScStart and \ref ruScEnd macros.
 * @return true on success, false on failure
 */
RUAPI bool ruScLock(void);

/**
 * \brief Unlock string cache after string definition.
 * This is for usage by the \ref ruScStart and \ref ruScEnd macros.
 */
RUAPI void ruScUnlock(void);

/**
 * \brief Store string in cache and log that.
 *
 * This is for usage by the \ref ruScStart and \ref ruScEnd macros.
 *
 * @param str address to string to be stored. String is used as map key and the
 *            address as its value.
 * @param filePath file path of the source file where the string is defined
 * @param func function name where the string is defined
 * @param line line number where the string is defined
 */
RUAPI void ruScStore(alloc_chars* str, trans_chars filePath,
                     trans_chars func, int32_t line);

/**
 * @}
 */
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif //REGIFY_UTIL_STRINGCACHE_H
