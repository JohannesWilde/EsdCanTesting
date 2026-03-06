
#include <bitset>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>


using namespace std;

size_t constexpr bitsPerByte = 8;

static std::vector<uint8_t> dataToStream(std::vector<uint8_t> const & data,
                                         size_t const dataBitSize,
                                         size_t const firstBit,
                                         size_t const lastBit)
{
    size_t const pastLastBit = lastBit + 1;

    assert(dataBitSize > lastBit);

    size_t const numberOfBits = pastLastBit - firstBit;
    size_t const numberOfCompleteBytes = numberOfBits / bitsPerByte;
    size_t const numberOfTotalBytes = (numberOfBits + bitsPerByte - 1) / bitsPerByte;

    std::vector<uint8_t> shiftedData;
    shiftedData.reserve(numberOfTotalBytes);

    size_t const partialBitsLastUpper = pastLastBit % bitsPerByte;
    size_t const partialBitsLastLower = (0 == partialBitsLastUpper) ? 0 : bitsPerByte - partialBitsLastUpper;
    size_t const partialBitsFirstUpper = firstBit % bitsPerByte;
    size_t const partialBitsFirstLower = (0 == partialBitsFirstUpper) ? 0 : bitsPerByte - partialBitsFirstUpper;
    if (0 == partialBitsLastUpper)
    {
        size_t const lastByteIndex = pastLastBit / bitsPerByte - 1;
        size_t dataIndex = lastByteIndex;
        for (size_t index = 0; numberOfCompleteBytes > index; ++index)
        {
            shiftedData.push_back(data[dataIndex]);
            --dataIndex;
        }

        if (0 != partialBitsFirstLower)
        {
            assert(static_cast<size_t>(-1) != dataIndex); // This should never happen if firstBit % bitsPerByte != 0.
            uint8_t const currentValue = data[dataIndex];

            shiftedData.push_back(currentValue & ((1 << partialBitsFirstLower) - 1));
        }
        else
        {
            // intentionally empty
        }
    }
    else
    {
        size_t const indexLastByte = pastLastBit / bitsPerByte;
        size_t dataIndex = indexLastByte;
        for (size_t index = 0; numberOfCompleteBytes > index; ++index)
        {
            uint8_t const upperValue = data[dataIndex];
            assert(0 != dataIndex); // This should never happen here.
            --dataIndex;
            uint8_t const lowerValue = data[dataIndex];

            uint8_t const shiftedValue = (upperValue >> partialBitsLastLower) | (lowerValue << partialBitsLastUpper);

            shiftedData.push_back(shiftedValue);
        }

        if (numberOfCompleteBytes != numberOfTotalBytes)
        {
            uint8_t const upperValue = data[dataIndex];

            uint8_t lowerValue = 0;
            if (0 < dataIndex)
            {
                lowerValue = data[dataIndex - 1];
            }
            else
            {
                // lowerValue = 0;
            }

            uint8_t const shiftedValue = (upperValue >> partialBitsLastLower) | (lowerValue << partialBitsLastUpper);



            uint8_t const cleanedShiftedValue = shiftedValue & ((1 << (partialBitsFirstLower == 0 ? bitsPerByte : partialBitsFirstLower)) - 1);

            shiftedData.push_back(cleanedShiftedValue);
        }
    }

    return shiftedData;
}

int main()
{

    // std::vector<uint8_t> const data{
    //     0xaa, 0x55, 0x24, 0x65, 0x78, 0x00, 0xcf, 0x38,
    // };

    // size_t const dataBitSize = 61;

    // // Both inclusive.
    // size_t const firstBit = 0;
    // size_t const lastBit = dataBitSize - 1;

    std::vector<uint8_t> const data{
        0xf7, 0xe0
    };

    size_t const dataBitSize = 11;

    // Both inclusive.
    size_t const firstBit = 0;
    size_t const lastBit = dataBitSize - 1;




    cout << "data: ";
    for (size_t index = 0; data.size() > index; ++index)
    {
        // cout << std::hex << static_cast<unsigned>(data[index]) << " ";
        cout << std::bitset<8>(data[index]) << " ";
    }
    cout << endl;



    std::vector<uint8_t> const stream = dataToStream(data, dataBitSize, firstBit, lastBit);


    cout << "shiftedData: ";
    for (size_t index = 0; stream.size() > index; ++index)
    {
        // cout << std::hex << static_cast<unsigned>(shiftedData[index]) << " ";
        cout << std::bitset<8>(stream[index]) << " ";
    }
    cout << endl;

    return 0;
}

