#ifndef STORAGE_H
#define STORAGE_H
// Generic template container
template <typename T>
class Storage {
private:
    T   data[100];
    int count;
public:
    Storage() : count(0) {}
    bool add(const T& item) {
        if (count >= 100) return false;
        data[count++] = item;
        return true;
    }
    bool removeByID(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i] == id) {
                // Shift elements left
                for (int j = i; j < count - 1; j++)
                    data[j] = data[j + 1];
                count--;
                return true;
            }
        }
        return false;
    }
    T* findByID(int id) {
        for (int i = 0; i < count; i++) {
            if (data[i] == id) return &data[i];
        }
        return nullptr;
    }
    T* getAll() { return data; }
    int size() const { return count; }
    void clear() { count = 0; }
};

#endif