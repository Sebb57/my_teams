#ifndef _DLLOADER_HPP_
    #define _DLLOADER_HPP_
    #include <stdexcept>
    #include <string>
    #include <dlfcn.h>

template <typename T>
class DLLoader {
    private:
        void *_handle;
        std::string _libPath;

    public:
        DLLoader(const std::string &path) : _libPath(path) {
            _handle = dlopen(path.c_str(), RTLD_LAZY);
            if (!_handle) {
                throw std::runtime_error(dlerror());
            }
        }

        ~DLLoader() {
            if (_handle) dlclose(_handle);
        }

        template <typename... Args>
        T* getInstance(const std::string& entryPointSymbol, Args&&... args) {

            using FactoryFunc = T* (*)(Args...);

            void* sym = dlsym(_handle, entryPointSymbol.c_str());

            char* error = dlerror();
            if (error != nullptr)
                throw std::runtime_error(error);

            FactoryFunc func = reinterpret_cast<FactoryFunc>(sym);

            return func(std::forward<Args>(args)...);
        }
};
#endif