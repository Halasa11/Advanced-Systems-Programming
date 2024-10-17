// Reference counting template class
template <typename T>
class RefCounted {
private:
    T* data;           // Pointer to the object being reference-counted
    int* ref_count;    // Pointer to the reference count

    // Helper function to decrement the reference count and clean up
    void cleanup() {
        if (ref_count && --(*ref_count) == 0) {
            delete data;      // Delete the object
            delete ref_count; // Delete the reference count
        }
    }

public:
    // Constructor
    RefCounted(T* ptr = nullptr) : data(ptr), ref_count(new int(1)) {}

    // Copy constructor
    RefCounted(const RefCounted& other) : data(other.data), ref_count(other.ref_count) {
        if (ref_count) {
            (*ref_count)++;  // Increment reference count
        }
    }

    // Assignment operator
    RefCounted& operator=(const RefCounted& other) {
        if (this != &other) {
            cleanup();  // Release the current object

            // Copy the data and reference count from the other object
            data = other.data;
            ref_count = other.ref_count;
            if (ref_count) {
                (*ref_count)++;  // Increment the reference count
            }
        }
        return *this;
    }

    // Destructor
    ~RefCounted() {
        cleanup();
    }

    // Access the object
    T* get() const { return data; }

    // Get the reference count (for debugging or informational purposes)
    int getRefCount() const {
        return *ref_count;
    }
};