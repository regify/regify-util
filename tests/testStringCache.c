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
#include "tests.h"

static const char *failText = "%s failed wanted ret '%d' but got '%d'";

START_TEST(api) {
    int32_t ret, exp;
    perm_chars test = "no ruScClaim";
    ruScStart(var1);
    var1 = ruStrDup(("test var1"));
    ruScEnd(var1);
    fail_unless(NULL == var1, failText, test, NULL, var1);

    test = "1 ruScClaim";
    ruScClaim();
    ruScStart(var2);
    var2 = ruStrDup(("test var2"));
    ruScEnd(var2);
    fail_if(NULL == var2, failText, test, NULL, var2);

    test = "2 ruScClaim";
    ruScClaim();
    ruScStart(var3);
    var3 = ruStrDup(("test var3"));
    ruScEnd(var3);
    fail_if(NULL == var3, failText, test, NULL, var3);

    test = "2 ruScRelease";
    ruScRelease();
    fail_if(NULL == var2, failText, test, NULL, var2);
    fail_if(NULL == var3, failText, test, NULL, var3);

    test = "1 ruScRelease";
    ruScRelease();
    fail_unless(NULL == var2, failText, test, NULL, var2);
    fail_unless(NULL == var3, failText, test, NULL, var3);

    test = "extra ruScRelease";
    ruScRelease();
    fail_unless(NULL == var2, failText, test, NULL, var2);
    fail_unless(NULL == var3, failText, test, NULL, var3);
}
END_TEST

TCase* scTests(void) {
    TCase *tcase = tcase_create ( "stringCache" );
    tcase_add_test(tcase, api);
    return tcase;
}
