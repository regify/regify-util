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
#include "lib.h"

static ruMutex scmux = NULL;
static int screfs = 0;
static bool scup = false;
static ruMap scmap = NULL;

static ptr clearScRef(ptr o) {
    perm_chars* str = (perm_chars*)o;
    ruDbgLogf("Freeing string key: 0x%x val: '%s'", o, *str);
    *str = NULL;
    return NULL;
}

void ruScClaim(void) {
    // I know this isn't thread safe, so just call it once then.
    if (!scup) {
        if(!scmux) {
            scmux = ruMutexInit();
            ruInfoLogf("Init mux at %p", scmux);
        } else {
            ruDbgLogf("mux exists at %p", scmux);
        }
        // This key is basically an int pointer since we work with
        // pointers, however we use a specific free function which insures the
        // given static address is set to NULL again, so it can be reset in case
        // freeSqlStore is called multiple times.
        if (!scmap) {
            scmap = ruMapNew(ruTypePtr(clearScRef), ruTypeStrFree());
            ruInfoLogf("Init map at %p", scmap);
        } else {
            ruDbgLogf("map exists at %p", scmap);
        }
        scup = true;
    }
    screfs++;
    ruVerbLogf("refs at: %d", screfs);
}

void ruScRelease(void) {
    screfs--;
    ruVerbLogf("refs at: %d", screfs);
    if (screfs < 1) {
        if (scup) {
            // no more
            scup = false;
            ruInfoLogf("Freeing sqls: %p sqlmux: %p", scmap, scmux);
            scmap = ruMapFree(scmap);
            scmux = ruMutexFree(scmux);
        } else {
            ruWarnLog("Ignoring extra ruScRelease");
        }
        screfs = 0;
    }
}

bool ruScLock(void) {
    if (scup) {
        ruMutexLock(scmux);
        return true;
    }
    return false;
}

void ruScUnlock(void) {
    if (scup) ruMutexUnlock(scmux);
}

void ruScStore(alloc_chars* str, trans_chars filePath,
                 trans_chars func, int32_t line) {
    if (!scup) return;
    if (ruMapHas(scmap, str, NULL)) {
        // collisions only happen if a variable is assigned twice
        perm_chars file = ruBaseName(filePath);
        ruHandleFatal("duplicate sql address key 0x%p = '%s' at %s(%s:%d)",
                    (ptr)str, *str, func, file, line);
    }
    ruMapPut(scmap, str, *str);
}
