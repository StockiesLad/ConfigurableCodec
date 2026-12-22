cmake_minimum_required(VERSION 4.4)
project(ConfigurableCodec)

set(CMAKE_CXX_STANDARD 20)

add_executable(ConfigurableCodec main.cpp
        ConfigurableCodec.cpp
        ConfigurableCodec.h
        serialisation/Serialisation.h
        compression/Compressor.h
        signature/Signer.cpp
        signature/Signer.h
        cipher/Encrypter.cpp
        cipher/Cipher.h
        packet/Pizzafier.cpp
        packet/Pizzafier.h
        transmission/Transmitter.cpp
        transmission/Transmitter.h
        parity/Parity.cpp
        parity/Parity.h
        serialisation/ByteSource.h
        serialisation/DataSource.h
        compression/ByteHuffmanCompressor.h
)
