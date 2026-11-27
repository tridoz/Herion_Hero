//
// Created by trida on 1/4/26.
//

#ifndef HERION_HERO_FILEOPENER_HPP
#define HERION_HERO_FILEOPENER_HPP

#include "../../Exceptions/hpp/HerionFileException.hpp"
#include "Logger.hpp"
#include <filesystem>
#include <fstream>

class FileOpener {
  private:
    static std::string base_path;

  public:
    /**
     * @brief Open an ifstream
     *
     * @param input std::ifstream&
     * @param filepath const std::string&
     *
     * @throw HerionException::File::FileNotFound
     * @throw HerionException::File::FileOpen
     */
    static auto OpenFileInput(std::ifstream&, const std::string&) -> void;

    /**
     * @brief Open an ofstream
     *
     * @param output std::ofstream&
     * @param filepath const std::string&
     *
     * @throw HerionException::File::FileNotFound
     * @throw HerionException::File::FileOpen
     */
    static auto OpenFileOutput(std::ofstream&, const std::string&) -> void;

    /**
     * @brief Check if a filepath exsist
     *
     * @param filepath const std::string&
     *
     * @return bool
     */
    static auto VerifyPathExsistance(const std::string&) -> bool;
};

#endif // HERION_HERO_FILEOPENER_HPP
