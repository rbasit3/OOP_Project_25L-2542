#ifndef VALIDATOR_H
#define VALIDATOR_H
#include <iostream>
#include <ctime>
using namespace std;
// The ONLY class permitted to contain input validation logic.
class Validator {
public:

    //Manual character helpers
    static bool isDigit(char c)  { return c >= '0' && c <= '9'; }
    static bool isAlpha(char c)  { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
    static bool isSpace(char c)  { return c == ' ' || c == '\t'; }
    static char toLower(char c) {
        if (c >= 'A' && c <= 'Z') return c + 32;
        return c;
    }
    static int strLen(const char* s) {
        int i = 0;
        while (s[i] != '\0') i++;
        return i;
    }
    static bool strEqual(const char* a, const char* b) {
        int i = 0;
        while (a[i] != '\0' && b[i] != '\0') {
            if (a[i] != b[i]) return false;
            i++;
        }
        return a[i] == '\0' && b[i] == '\0';
    }
    // Case-insensitive compare — manual tolower on each character
    static bool strEqualCI(const char* a, const char* b) {
        int i = 0;
        while (a[i] != '\0' && b[i] != '\0') {
            if (toLower(a[i]) != toLower(b[i])) return false;
            i++;
        }
        return a[i] == '\0' && b[i] == '\0';
    }

    // ---- Parse integer from char buffer ----
    static int parseInt(const char* s) {
        int result = 0;
        int i = 0;
        bool neg = false;
        if (s[0] == '-') { neg = true; i++; }
        while (s[i] != '\0') {
            if (!isDigit(s[i])) return -1;
            result = result * 10 + (s[i] - '0');
            i++;
        }
        return neg ? -result : result;
    }

    //Parse float from char buffer
    static float parseFloat(const char* s) {
        float result = 0.0f;
        int   i      = 0;
        while (s[i] != '\0' && s[i] != '.') {
            if (!isDigit(s[i])) return -1.0f;
            result = result * 10.0f + (float)(s[i] - '0');
            i++;
        }
        if (s[i] == '.') {
            i++;
            float frac = 0.1f;
            while (s[i] != '\0') {
                if (!isDigit(s[i])) return -1.0f;
                result += (float)(s[i] - '0') * frac;
                frac *= 0.1f;
                i++;
            }
        }
        return result;
    }

    //Validate positive float (> 0)
    static bool isPositiveFloat(const char* s) {
        float v = parseFloat(s);
        return v > 0.0f;
    }

    //Validate contact (exactly 11 digits, all numeric)
    static bool isValidContact(const char* s) {
        int len = strLen(s);
        if (len != 11) return false;
        for (int i = 0; i < 11; i++)
            if (!isDigit(s[i])) return false;
        return true;
    }

    //Validate password (minimum 6 characters)
    static bool isValidPassword(const char* s) {
        return strLen(s) >= 6;
    }

    //Validate date DD-MM-YYYY
    // Day 01-31, Month 01-12, Year >= current year
    static bool isValidDate(const char* s) {
        // Format: DD-MM-YYYY (exactly 10 chars)
        if (strLen(s) != 10) return false;
        if (s[2] != '-' || s[5] != '-') return false;
        for (int i = 0; i < 10; i++) {
            if (i == 2 || i == 5) continue;
            if (!isDigit(s[i])) return false;
        }
        int day   = (s[0]-'0')*10 + (s[1]-'0');
        int month = (s[3]-'0')*10 + (s[4]-'0');
        int year  = (s[6]-'0')*1000 + (s[7]-'0')*100 +
                    (s[8]-'0')*10   + (s[9]-'0');

        if (day < 1 || day > 31)   return false;
        if (month < 1 || month > 12) return false;
        // Year must be current year or later
        time_t now = time(nullptr);
        tm* t = localtime(&now);
        int currentYear = t->tm_year + 1900;
        if (year < currentYear) return false;

        return true;
    }
    // ---- Validate time slot (one of 8 fixed slots)
    static bool isValidSlot(const char* s) {
        const char* slots[] = {
            "09:00","10:00","11:00","12:00",
            "13:00","14:00","15:00","16:00"
        };
        for (int i = 0; i < 8; i++) {
            if (strEqual(s, slots[i])) return true;
        }
        return false;
    }

    //Validate menu choice (1..max)
    static bool isValidMenuChoice(const char* s, int max) {
        int v = parseInt(s);
        return v >= 1 && v <= max;
    }

    //Validate positive integer
    static bool isPositiveInt(const char* s) {
        int v = parseInt(s);
        return v > 0;
    }

    //Get today's date as DD-MM-YYYY
    static void getTodayDate(char* buf) {
        time_t now = time(nullptr);
        tm* t = localtime(&now);
        char tmp[20];
        strftime(tmp, 20, "%d-%m-%Y", t);
        int i = 0;
        while (tmp[i] != '\0') { buf[i] = tmp[i]; i++; }
        buf[i] = '\0';
    }

    // ---- Parse date into day,month,year ----
    static void parseDate(const char* s, int& day, int& month, int& year) {
        day   = (s[0]-'0')*10 + (s[1]-'0');
        month = (s[3]-'0')*10 + (s[4]-'0');
        year  = (s[6]-'0')*1000 + (s[7]-'0')*100 +
                (s[8]-'0')*10   + (s[9]-'0');
    }
    // ---- Days difference between two DD-MM-YYYY dates (a - b) ----
    static double dateDiffDays(const char* a, const char* b) {
        int da, ma, ya, db, mb, yb;
        parseDate(a, da, ma, ya);
        parseDate(b, db, mb, yb);
        tm ta = {};
        ta.tm_mday = da; ta.tm_mon = ma - 1; ta.tm_year = ya - 1900;
        time_t ta_t = mktime(&ta);
        tm tb = {};
        tb.tm_mday = db; tb.tm_mon = mb - 1; tb.tm_year = yb - 1900;
        time_t tb_t = mktime(&tb);

        return difftime(ta_t, tb_t) / 86400.0;
    }
    // ---- Compare two DD-MM-YYYY dates: returns -1,0,1 ----
    static int compareDates(const char* a, const char* b) {
        int da, ma, ya, db, mb, yb;
        parseDate(a, da, ma, ya);
        parseDate(b, db, mb, yb);
        if (ya != yb) return ya < yb ? -1 : 1;
        if (ma != mb) return ma < mb ? -1 : 1;
        if (da != db) return da < db ? -1 : 1;
        return 0;
    }
    // ---- Compare two HH:MM time slots ----
    static int compareSlots(const char* a, const char* b) {
        int ha = (a[0]-'0')*10 + (a[1]-'0');
        int hb = (b[0]-'0')*10 + (b[1]-'0');
        if (ha != hb) return ha < hb ? -1 : 1;
        int mina = (a[3]-'0')*10 + (a[4]-'0');
        int minb = (b[3]-'0')*10 + (b[4]-'0');
        if (mina != minb) return mina < minb ? -1 : 1;
        return 0;
    }
    // ---- Read a line from cin into buf (max len) ----
    static void readLine(char* buf, int maxLen) {
        int i = 0;
        char c;
        while (i < maxLen - 1) {
            if (!cin.get(c)) break;
            if (c == '\n') break;
            buf[i++] = c;
        }
        buf[i] = '\0';
    }
    //Copy string
    static void strCopy(char* dest, const char* src, int maxLen) {
        int i = 0;
        while (src[i] != '\0' && i < maxLen - 1) { dest[i] = src[i]; i++; }
        dest[i] = '\0';
    }
    //Float to char array (simple, 2 decimal places)
    static void floatToStr(float val, char* buf) {
        int intPart = (int)val;
        int fracPart = (int)((val - intPart) * 100 + 0.5f);
        // Handle negative edge
        if (fracPart < 0) fracPart = -fracPart;
        // convert intPart
        char tmp[30];
        int i = 0;
        if (intPart == 0) { tmp[i++] = '0'; }
        else {
            int n = intPart;
            while (n > 0) { tmp[i++] = '0' + (n % 10); n /= 10; }
            // reverse
            for (int a = 0, b = i-1; a < b; a++, b--) {
                char t = tmp[a]; tmp[a] = tmp[b]; tmp[b] = t;
            }
        }
        tmp[i++] = '.';
        tmp[i++] = '0' + (fracPart / 10);
        tmp[i++] = '0' + (fracPart % 10);
        tmp[i]   = '\0';
        strCopy(buf, tmp, 30);
    }
};

#endif