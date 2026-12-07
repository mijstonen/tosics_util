/// -*- C++ -*- file: fingerprint4.hpp  ///
#pragma once
#ifndef FINGERPRINT4_HPP_
#  define FINGERPRINT4_HPP_ 1
namespace tosics::util {

extern uint32_t LittleEndianCrc32Table[256];


class BitShifter
{
    uint64_t m_shiftbuffer=0;
    uint16_t m_bitshiftCnt=0;

  public:
    static constexpr uint16_t MAX_SHIFT_OF_BITS = ( ( sizeof m_shiftbuffer )* 8 )- 1;

        static uint16_t
    MaxBitsToShiftOutRight(uint64_t _bits_from) // count shift operations needed to remove any bit bit set from _bits_from
    {
        return static_cast<uint16_t>(std::bit_width(_bits_from));
    }

    BitShifter(uint64_t  const& _shiftbuffer=0ull)
    : m_shiftbuffer(_shiftbuffer)
    {
    }
        uint64_t
    shiftbuffer() const
    {
        return m_shiftbuffer;
    }
        void
    shiftbuffer(uint64_t const& _shiftbuffer)
    {
        m_shiftbuffer= _shiftbuffer;
    }
        void
    update_bitshiftCnt()
    {
        m_bitshiftCnt = MaxBitsToShiftOutRight(m_shiftbuffer);
    }
        uint16_t
    bitshiftCnt() const
    {
        return m_bitshiftCnt;
    }
        void
    inShiftLeft(uint64_t const& _value, uint16_t const&  _bits)
    {
        if ( EXPECT_false_FROM(_bits > MAX_SHIFT_OF_BITS) ) {
            m_bitshiftCnt= MAX_SHIFT_OF_BITS+ 1;
            m_shiftbuffer= _value;
            return;
        }
        m_bitshiftCnt+= _bits;
        ( m_shiftbuffer<<= _bits )|= ( _value & Mask(_bits) );
    }
        uint64_t
    outShiftRight(uint16_t _bits)
    {
        if ( EXPECT_false_FROM( _bits > MAX_SHIFT_OF_BITS ) ) {
            decltype(m_shiftbuffer) out = m_shiftbuffer;
            m_shiftbuffer= 0;
            m_bitshiftCnt= 0;
            return out;
        }
        if ( _bits> m_bitshiftCnt ) {
            _bits= m_bitshiftCnt;
            m_bitshiftCnt= 0;
        }
        else {
            m_bitshiftCnt-= _bits;
        }

        decltype(m_shiftbuffer) out= m_shiftbuffer & Mask(_bits);
        m_shiftbuffer>>= _bits;
        return out;
    }
};
///////////////////////////////////////

class SHA1
: public sha1::SHA1
{
    using sha1::SHA1::SHA1;
    using sha1::SHA1::processBytes;
    constexpr static char NUMS_0_63_TO_CHAR[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzØø";
    constexpr static uint32_t CRC32_COMPLEMENT = ~uint32_t(0);
    uint32_t m_heur= CRC32_COMPLEMENT;
    // Unchecked deliberately oversized buffer, is OK because known fixed number of bytes are needed.

  public:   using outputbuffer_type = char[80];  // use it extern for output buffer post processing
  private:

    outputbuffer_type m_outputbuffer;  // worst case is 3 + 1 + 2*16 + 1 + 2*16 + 1 + 2*4 = 78 bytes

        void
    process6uint32wordsTo38Chars(
                        uint32_t const& _word11, uint32_t const& _word12, uint32_t const& _word13,
                        uint32_t const& _word21, uint32_t const& _word22, uint32_t const& _word23)
    {

        uint64_t is62cnt=0,is63cnt=0, has3bitsCnt=0, otherCnt=0;
        uint64_t sum=0;
        BitShifter bs;
        char *pUnc64=m_outputbuffer+3;
        memset(m_outputbuffer, 0, sizeof m_outputbuffer);
#ifndef NDEBUG
        char const* outputbuffer_max_last= m_outputbuffer+ ( sizeof m_outputbuffer )- 1;

// CRC_32 test, TODO move to production test, at least flip the condition to 0  once it passes.
        {
            uint32_t test_heur= CRC32_COMPLEMENT;
            static constexpr char testvector[]= "123456789";
            tosics::util::SHA1::Bussybox_crc32_block_endian0( test_heur , testvector, sizeof(testvector)-1);
            uint32_t const result= test_heur^CRC32_COMPLEMENT;
            ASSERT( result== 0xCBF43926u );
        }
#else

#endif // NDEBUG
            auto
        encode6BitsToChar=[&]()
        {
            ASSERT( pUnc64< outputbuffer_max_last );
            uint64_t index = bs.outShiftRight( 6);
            sum+=index;
            switch (index) {

                case  7: case 11: case 13: case 14: case 19:
                case 21: case 22: case 25: case 26: case 28:
                case 35: case 37: case 38: case 41: case 42:
                case 44: case 49: case 50: case 52: case 56:
                    ++has3bitsCnt;
                    *pUnc64++ = NUMS_0_63_TO_CHAR[ index];
                    break;

                case 62:
                    ++is62cnt;
                    *pUnc64++ = NUMS_0_63_TO_CHAR[62];
                    *pUnc64++ = NUMS_0_63_TO_CHAR[63];
                    break;

                case 63:
                    ++is63cnt;
                    *pUnc64++ = NUMS_0_63_TO_CHAR[64];
                    *pUnc64++ = NUMS_0_63_TO_CHAR[65];
                    break;

                default:
                    ++otherCnt;
                    *pUnc64++ = NUMS_0_63_TO_CHAR[ index];
            }
        };
            auto
        prSeparator = [&pUnc64](unsigned char /*optional*/ _sepChar='_')
        {
            // separation dot
            *pUnc64++ = _sepChar;
        };
            auto
        process_30bit = [&](uint32_t const& _word)
        {
            bs.inShiftLeft(_word, 32);
            // 32 in, 5*6bit bit out, 2 bit stuk for later processing
            encode6BitsToChar();encode6BitsToChar();encode6BitsToChar();
            encode6BitsToChar();encode6BitsToChar();
        };
            auto
        process_96bit_group = [&](uint32_t const& _w1, uint32_t const& _w2, uint32_t const& _w3)
        {
            // 3*32 bin in, but 3*30 bit out
            process_30bit(_w1);process_30bit(_w2);process_30bit(_w3);
            // 3*2 bits where remaining, is 6 bits more to process
            encode6BitsToChar();
        };


        //////////////////////////////////////
        //
        //  process6uint32wordsTo38Chars main
        //
        //////////////////////////////////////


        sum= 0;

        // 5*32 bit sha and 1 32 bit crc in, 2*96 bit out
        prSeparator();
        process_96bit_group(_word11, _word12, _word13);
        prSeparator();
        process_96bit_group(_word21, _word22, _word23);
        prSeparator();

        uint64_t profile= ( sum<< 10 )+ ( is62cnt<< 5 ) + is63cnt;
        bs.shiftbuffer( profile );
        bs.update_bitshiftCnt();

        sum= 0;
        encode6BitsToChar();encode6BitsToChar();encode6BitsToChar();//encode6BitsToChar();
        ASSERT( pUnc64<= outputbuffer_max_last );

        m_outputbuffer[0] = NUMS_0_63_TO_CHAR[ 10+ has3bitsCnt ];  // always fits because has3bitsCnt<=36
        m_outputbuffer[1] = NUMS_0_63_TO_CHAR[ otherCnt]; // always fits because otherCnt<=36

        // ddisharmonic primes weighted sum calculation
        auto weighted_sum= ( bs.shiftbuffer()*1039 )+ ( is63cnt*43 )+ is62cnt;
        // use distributed prime numbers to generate a 0..62 index, not using Ø or ø
        auto alNumindex = (weighted_sum % 17) + (weighted_sum % 19) + (weighted_sum % 29);
        m_outputbuffer[2] = NUMS_0_63_TO_CHAR[ alNumindex];
    }// process6uint32wordsTo38Chars()


  public:
        static void
    Bussybox_crc32_block_endian0(uint32_t& _heur_, const void* const _data, size_t _len)
    {
        for(auto pDataByte= static_cast<uint8_t const*>(_data), end= pDataByte+_len;
            pDataByte< end; ++pDataByte) {
            uint8_t lecTableItemIndex(static_cast<uint8_t>(_heur_) ^ *pDataByte);
            _heur_ = LittleEndianCrc32Table[ lecTableItemIndex] ^ ( _heur_>> 8 );
        }
    }
        void
    processBytes(const void* const _data, size_t _len)
    {
        (void) sha1::SHA1::processBytes(_data,_len);
        Bussybox_crc32_block_endian0( this->m_heur , _data, _len);
    }
        void
    processString( std::string _s )
    {
        this->processBytes( static_cast<void const*>( _s.data()), _s.length());
    }
        char const *
    outputbuffer()
    {
        return m_outputbuffer;
    }
        char const*
    make_digest_string()
    {
        sha1::SHA1::digest32_t digest;//array of int32 decays to pointer, which allows modification in getDigest() call.
        getDigest(/*output to*/digest);
        sprintf( m_outputbuffer, "%04x%04x%04x%04x%04x%04x",
                 digest[0],digest[1],digest[2],digest[3],digest[4],m_heur);
        return m_outputbuffer;
    }
        char const *
    make_fingerprint()
    {
        sha1::SHA1::digest32_t digest;
        sha1::SHA1::getDigest(/*output to*/digest);
        process6uint32wordsTo38Chars(digest[0], digest[1], digest[2], digest[3], digest[4], m_heur^CRC32_COMPLEMENT);
        return outputbuffer();
    }
};

} // namespace tosics::util
#endif // FINGERPRINT4_HPP_ 1
