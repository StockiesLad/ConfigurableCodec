cmake_minimum_required(VERSION 4.4)
project(ConfigurableCodec)

set(CMAKE_CXX_STANDARD 23)

add_executable(ConfigurableCodec src/main.cpp
        src/ConfigurableCodec.h
        src/serialisation/Serialisation.h
        src/compression/Compressor.h
        src/signature/Signer.cpp
        src/signature/Signer.h
        src/cipher/Encrypter.cpp
        src/cipher/Cipher.h
        src/packet/Pizzafier.cpp
        src/packet/Pizzafier.h
        src/transmission/Transmitter.h
        src/parity/Parity.cpp
        src/parity/Parity.h
        src/serialisation/ByteSource.h
        src/serialisation/DataSource.h
        src/compression/ByteStandardHuffmanCompressor.h
        src/compression/CompressionUtils.cpp
        src/test/TestableTransform.h
        src/transmission/LocalTransmitter.h
)
