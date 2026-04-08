#ifndef __GUIFILE_HPP__
#define __GUIFILE_HPP__

#include "GUIElement/Layout.hpp"
#include <string>
#include <memory>

class GUIFile
{
public:
    void LoadFile(const std::string& filename);
    void writeFile(const std::string& filename);

    Layout* getLayout() const;  // returns root.get(), nullptr if not loaded
    void clear();

private:
    std::unique_ptr<Layout> root;

    bool fileCheck(const std::string& filename) const;
};

#endif
