//
// Created by andrew on 3/05/24.
//

#include "../include/bytestreamToUMP.h"
#include "../include/umpToBytestream.h"
#include "../include/umpToMIDI1Protocol.h"
#include "../include/umpMessageCreate.h"
#include "../include/umpProcessor.h"
#include <cstdio>

#include "umpToMIDI2Protocol.h"

void runMIDICITests();

bytestreamToUMP BS2UMP;
umpToBytestream UMP2BS;
umpToMIDI1Protocol UMP2M1;
umpToMIDI2Protocol UMP2M2;

int testPassed = 0;
int testFailed = 0;

void passFail (uint32_t v1, uint32_t v2)
{
    if(v1 == v2)
    {
        printf(".");
        testPassed++;
    }else
    {
        printf(" fail %#08x != %#08x ", v1, v2);
        testFailed++;
    }
}

void testRun_bsToUmp(const char* heading, uint8_t *bytes, int btyelength, uint32_t * testCheck, int outlength)
{
    printf("%s", heading);

    int testCounter = 0;

    for(int i=0; i<btyelength; i++){
        BS2UMP.bytestreamParse(bytes[i]);
       // printf(" byte in %#02x \n", bytes[i]);
        while(BS2UMP.availableUMP()){
            uint32_t ump = BS2UMP.readUMP();
            //printf(" UMP out %#08x \n", ump);
            //ump contains a ump 32 bit value. UMP messages that have 64bit will produce 2 UMP words
            if(testCounter < outlength) passFail(ump, testCheck[testCounter]);
            testCounter++;

        }
    }
    printf(" length :");passFail (outlength, testCounter);
    printf("\n");
}

void testRun_umpToBs(const char* heading, uint8_t *testBytes, uint32_t * umps, int umplength, int outlength)
{
    printf("%s", heading);

    int testCounter = 0;

    for(int i=0; i<umplength; i++){
        UMP2BS.UMPStreamParse(umps[i]);
        while(UMP2BS.availableBS()){
            uint8_t byte = UMP2BS.readBS();
            //ump contains a ump 32 bit value. UMP messages that have 64bit will produce 2 UMP words
            if(testCounter < outlength) passFail(byte, testBytes[testCounter]);
            testCounter++;

        }
    }
    printf(" length :");passFail (outlength, testCounter);
    printf("\n");
}

void testRun_umpToM1(const char* heading, uint32_t * in, int inlength, uint32_t * out, int outlength)
{
    va_list args;
    vprintf (heading, args);

    int testCounter = 0;


    for(int i=0; i<inlength; i++){
        UMP2M1.UMPStreamParse(in[i]);
        while(UMP2M1.availableUMP()){
            uint32_t newUmp = UMP2M1.readUMP();
            //ump contains a ump 32 bit value. UMP messages that have 64bit will produce 2 UMP words
            passFail (newUmp, out[testCounter++]);
        }
    }
    printf(" length :");passFail (outlength, testCounter);
    printf("\n");
}

void testRun_umpToM2(const char* heading, uint32_t * in, int inlength, uint32_t * out, int outlength)
{
    va_list args;
    vprintf (heading, args);

    int testCounter = 0;


    for(int i=0; i<inlength; i++){
        UMP2M2.UMPStreamParse(in[i]);
        while(UMP2M2.availableUMP()){
            uint32_t newUmp = UMP2M2.readUMP();
            //ump contains a ump 32 bit value. UMP messages that have 64bit will produce 2 UMP words
            passFail (newUmp, out[testCounter++]);
        }
    }
    printf(" length :");passFail (outlength, testCounter);
    printf("\n");
}


void testRun_umpToump(const char* heading, uint32_t * in, int inlength, uint32_t * out)
{
    va_list args;
    vprintf (heading, args);
    for(int i=0; i<inlength; i++){
        passFail (in[i], out[i]);
    }
    printf("\n");
}

int main(){
    printf("Starting Tests...\n");

    //******** ByteSteam to UMP ***************
    printf("ByteSteam to UMP \n");

    uint8_t bytesF8[] =
    {
        // 12 bytes total. This reflects what happens with inMusic drivers
        0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    uint32_t testF8[] = {0x10f80000};
    testRun_bsToUmp(" Test InMusic F8: ", bytesF8, 12, testF8,1);

    uint8_t bytes1[] = {0x81, 0x60, 0x50, 0x70, 0x70};
    uint32_t tests1[] = {0x20816050, 0x20817070};
    testRun_bsToUmp(" Test 1 Note On w/running status: ", bytes1, 5, tests1,2);

    uint8_t bytes2[] = {0xF8};
    uint32_t tests2[] = {0x10f80000};
    testRun_bsToUmp(" Test 2 System Message 1 byte: ", bytes2, 1, tests2,1);

    uint8_t bytes3[] = {0xC6, 0x40};
    uint32_t tests3[] = {0x20c64000};
    testRun_bsToUmp(" Test 3 PC 2 bytes : ", bytes3, 2, tests3,1);

    uint8_t bytes4[] = {0xF0, 0x7E, 0x7F, 0x0D, 0x70, 0x02, 0x4B, 0x60, 0x7A, 0x73, 0x7F, 0x7F, 0x7F, 0x7F, 0x7D,
        0x00 , 0x00, 0x00 , 0x00, 0x01 , 0x00, 0x00 , 0x00 , 0x03 , 0x00, 0x00, 0x00 , 0x10 , 0x00 , 0x00, 0x00, 0xF7};
    uint32_t tests4[] = {
        0x30167e7f, 0x0d70024b,
        0x3026607a, 0x737f7f7f,
        0x30267f7d, 0x00000000,
        0x30260100,0x00000300,
        0x30360000,0x10000000
    };
    testRun_bsToUmp(" Test 4 Sysex : ", bytes4, 32, tests4,10);

    testRun_bsToUmp(" ReTest InMusic F8: ", bytesF8, 12, testF8,1);

    //Let's Send bad UMP Data
    uint32_t tests5_bad[] = {0x10F47F7F};
    uint8_t bytes5_bad[] = {0xF4, 0x7F, 0x7F,0x00,0x00};
    testRun_bsToUmp(" Test 9 Bad System Message : ", bytes5_bad, 5, tests5_bad,0);
    testRun_bsToUmp(" Test 10 Retest MT2 Note On w/running status: ", bytes1, 5, tests1,2);

    uint8_t bytesSyesex[] = {
            0xf0, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e,0x1d, 0x1f, 0xf7,
            0xf0, 0x2a, 0x2b, 0x2c, 0x2d, 0x2f, 0x3a, 0x3b,
            0xf8,
            0x3c, 0x3d, 0x3e, 0x3f, 0xf7,
            0xf0, 0x4a, 0x4b, 0x4c, 0x4d, 0x4f, 0xf7,

            0xf0, 0x5a, 0x5b,
            0xf8,
            0x5c, 0x5d, 0xf7,
            0xf0, 0x6a, 0x6b, 0x6c, 0xf7,
            0xf0, 0x7a, 0x7b, 0xf7,
            0xf8,
            0xf0, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
            0xf8,
            0x1a, 0x1b, 0x1c, 0x1d,
            0xf8,
            0x1e,0x1d, 0x1f, 0xf7

    };

    uint32_t testsSysex2[] = {
            0x30160a0b, 0x0c0d0e0f,
            0x30261a1b, 0x1c1d1e1d,
            0x30311f00, 0x000000,
            0x30162a2b, 0x2c2d2f3a,
            0x10f80000,
            0x30353b3c, 0x3d3e3f00,
            0x30054a4b, 0x4c4d4f00,
            0x10f80000,
            0x30045a5b, 0x5c5d0000,
            0x30036a6b, 0x6c000000,
            0x30027a7b, 0x00000000,
            0x10f80000,
            0x10f80000, //This is slightly out of order because otherwise of the way the parser handles end of sysex
            0x30160a0b, 0x0c0d0e0f,
            0x10f80000,
            0x30261a1b, 0x1c1d1e1d,
            0x30311f00, 0x000000
    };

    testRun_bsToUmp(" Test 11 sysex 2 w/Timing Clock : ", bytesSyesex, 70, testsSysex2,29);

    uint8_t bytesF7F7[] =
    {
        0xF0, 0x01, 0x02, 0x03, 0x04, 0x05,                     // Scenario 1: 5 data bytes no f7
        0xF0, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18,   // Scenario 2: 8 data bytes no f7
        0xF0, 0x21, 0x22, 0x23, 0x24, 0x25, 0xF7, 0xF7,         // Scenario 3: 5 data bytes, two f7
        0xF0, 0xF0, 0x31, 0x32, 0x33, 0x34, 0xF7,               // Scenario 4: 4 data bytes, two f0
    };

    uint32_t expectedWordsF7F7[] =
    {
        0x30050102, 0x03040500,                             // Complete before the next F0
        0x30161112, 0x13141516, 0x30321718, 0x00000000,     // Start + End before the next F0
        0x30052122, 0x23242500,                             // Ignore the extra F7
        0x30043132, 0x33340000,                             // Scenario 4:  SysEx Complete in one message with 4 data bytes

    };

    testRun_bsToUmp(" Test 12 BAD sysex with double F0,F7 : ", bytesF7F7, 30, expectedWordsF7F7,10);

    uint8_t bytesF790[] =
    {
    0xF0, 0x11 , 0x22 , 0x70 , 0x3C , 0x7F , 0x90 , 0x3E , 0x7F
    };

    uint32_t expectedWordsF790[] =
    {
        0x30051122, 0x703C7F00,                             // Complete before Note On
        0x20903E7F
    };

    testRun_bsToUmp(" Test 13 BAD sysex with F0,90 : ", bytesF790, 9, expectedWordsF790,3);

    uint8_t bytesF7902[] ={
        0xF0 , 0x11 , 0x22 ,
        0x90 , 0x3C , 0x7F ,
        0xF7 ,
        0x90 , 0x3E , 0x7F};

    uint32_t expectedWordsF7902[] =
    {
        0x30021122, 0x00000000,                             // Complete before Note On
        0x20903C7F,
        0x20903E7F
    };

    testRun_bsToUmp(" Test 15 BAD sysex with  F0,90, F7, 90 : ", bytesF7902, 10, expectedWordsF7902,4);


    uint8_t bytesF7903[] ={
        0xF0 , 0x11 , 0x12 ,
        0xF0 , 0x31 , 0x32 , 0x33 , 0x34 , 0xF7};

    uint32_t expectedWordsF7903[] =
    {
        0x30021112, 0x00000000,                             // Complete before the next F0
        0x30043132, 0x33340000,
    };

    testRun_bsToUmp(" Test 16 BAD sysex with  F0,F0, F7 : ", bytesF7903, 9, expectedWordsF7903,4);


    uint8_t bytesF7904[] ={
        0xF0 , 0x01 , 0x02 , 0x03 , 0x04 , 0x05 , 0x06 ,
        0x07 , 0x08 ,
        0x90 , 0x3C , 0x7F};

    uint32_t expectedWordsF7904[] =
    {
        0x30160102, 0x03040506,                             // Start, buffer full
        0x30320708, 0x00000000,                             // End with the bytes held when 0x90 arrived
        0x20903C7F
    };

    testRun_bsToUmp(" Test 17 BAD sysex with  F0, 8 bytes, 90 : ", bytesF7904, 12, expectedWordsF7904,5);

    uint8_t tune[] = {0xF0, 0x11, 0xF6, 0x22, 0xF7, 0x90, 0x3C, 0x7F, 0xF6, 0x40, 0x42};
    uint32_t tuneWords[] = {0x30011100, 0, 0x10F60000, 0x20903C7F, 0x10F60000};
    testRun_bsToUmp(" Tune Request ends SysEx and cancels running status: ", tune, 11, tuneWords, 5);

    uint8_t rtBytes[] = {0xF0, 0x11, 0xF9, 0x22, 0xFD, 0xF7, 0xF0, 0xF7};
    uint32_t rtWords[] = {0x30021122, 0, 0x30000000, 0};
    testRun_bsToUmp(" Ignore undefined Real-Time without interrupting SysEx: ", rtBytes, 8, rtWords, 4);

    BS2UMP.bytestreamParse(0xF0);
    BS2UMP.bytestreamParse(0x11);
    BS2UMP.dumpSysex7State(false);
    uint8_t afterFlush[] = {0x90, 0x3C, 0x7F};
    uint32_t flushWords[] = {0x30111100, 0, 0x30300000, 0, 0x20903C7F};
    testRun_bsToUmp(" Interrupt after a buffer flush: ", afterFlush, 3, flushWords, 5);


    //******** UMP ByteSteam  ***************
    printf("UMP to ByteSteam \n");
    uint8_t bytes5[] = {0x81, 0x60, 0x50, 0x81, 0x70, 0x70};
    uint32_t tests5[] = {0x20816050, 0x20817070};
    testRun_umpToBs(" Test 5 Note On: ", bytes5, tests5, 2,6);
    testRun_umpToBs(" Test 6 System Message 1 byte: ", bytes2,  tests2, 1,1);
    testRun_umpToBs(" Test 7 PC 2 bytes : ", bytes3,  tests3, 1,2);
    testRun_umpToBs(" Test 8 Sysex : ", bytes4,  tests4, 10,32);


    //UMP2BS.debug = true;
    testRun_umpToBs(" Test 9 Bad Data : ", bytes5_bad,  tests5_bad, 1,0);
    testRun_umpToBs(" ReTest 5 Note On: ", bytes5, tests5, 2,6);

    uint32_t interrupted[] = {0x30121122, 0, 0x20903C7F, 0x30223344, 0, 0x30325566, 0, 0x30017700, 0};
    uint8_t interruptedBytes[] = {0xF0, 0x11, 0x22, 0xF7, 0x90, 0x3C, 0x7F, 0xF0, 0x77, 0xF7};
    testRun_umpToBs(" Note On cancels SysEx, ignore its tail: ", interruptedBytes, interrupted, 9, 10);

    uint32_t interleaved[] = {0x30111100, 0, 0x31112200, 0, 0x10F80000, 0, 0x30213300, 0,
                              0x10F60000, 0x30314400, 0, 0x31315500, 0};
    uint8_t interleavedBytes[] = {0xF0, 0x11, 0xF0, 0x22, 0xF8, 0x33, 0xF7, 0xF6, 0x55, 0xF7};
    testRun_umpToBs(" Only interrupt the same group: ", interleavedBytes, interleaved, 13, 10);

    uint32_t rpnInterrupt[] = {0x30110100, 0, 0x40200001, 0, 0x30310200, 0};
    uint8_t rpnBytes[] = {0xF0, 1, 0xF7, 0xB0, 101, 0, 0xB0, 100, 1, 0xB0, 6, 0, 0xB0, 38, 0};
    testRun_umpToBs(" End plus a full RPN fits in the output buffer: ", rpnBytes, rpnInterrupt, 6, 15);

    uint32_t streamAndFlex[] = {0x30111100, 0, 0xF0000000, 0, 0, 0, 0x30212200, 0,
                                0xD0100000, 0, 0, 0, 0x30313300, 0, 0x30114400, 0, 0x30315500, 0};
    uint8_t streamAndFlexBytes[] = {0xF0, 0x11, 0x22, 0xF7, 0xF0, 0x44, 0x55, 0xF7};
    testRun_umpToBs(" Groupless Stream preserves SysEx, Flex Data interrupts: ", streamAndFlexBytes, streamAndFlex, 18, 8);

    UMP2BS.setFilterGroup(15);
    uint32_t filtered[] = {0x3F111100, 0, 0x20903C7F, 0x3F212200, 0, 0x1FF30100, 0x3F313300, 0, 0x3F114400, 0};
    uint8_t filteredBytes[] = {0xF0, 0x11, 0x22, 0xF7, 0xF3, 1, 0xF0, 0x44};
    testRun_umpToBs(" Filter another Group, interrupt with Song Select, then restart: ", filteredBytes, filtered, 10, 8);
    UMP2BS.resetBuffer();
    uint32_t afterReset[] = {0x2F903C7F};
    uint8_t noteBytes[] = {0x90, 0x3C, 0x7F};
    testRun_umpToBs(" Reset forgets open SysEx: ", noteBytes, afterReset, 1, 3);
    UMP2BS.setFilterGroup(255);

    //***** UMP2M1 *************
    printf("UMP to MIDI 1 Protocol \n");
    uint32_t in[] = {0x20816050, 0x20817070};
    testRun_umpToM1(" Test MIDI 1 : ", in,  2, in, 2);

    testRun_umpToM1(" Test SysEx : ", tests4,  10, tests4, 10);
    testRun_umpToM1(" Test System Msg : ", tests2,  1, tests2, 1);

    uint32_t in2[] = {0x40904000, 0xc1040000};
    uint32_t out2[] = {0x20904060};
    testRun_umpToM1(" Test MT4 : ", in2,  2, out2, 1);

    // ******** UMP2M2 ***********
    printf("UMP to MIDI 2 Protocol \n");
    testRun_umpToM2(" Test MIDI 2 : ", in2,  2, in2, 2);
    testRun_umpToM2(" Test MT2 Note On : ", out2,  1, in2, 2);

    uint32_t inMt2_PC1[] = {0x20B00001,0x20B0200A,0x20C04000};
    uint32_t outMt4_PC1[] = {0x40c00001,0x4000010A};
    testRun_umpToM2(" Test 6 MT 2 PC With Bank : ", inMt2_PC1, 3, outMt4_PC1,2);

    uint32_t inMt2_PC2[] = {0x20C64100};
    uint32_t outMt4_PC2[] = {0x40c60000,0x41000000};
    testRun_umpToM2(" Test 6 MT 2 PC No Bank : ", inMt2_PC2, 1, outMt4_PC2,2);

    uint32_t inMt2_RPN1[] = {0x20B66500, 0x20B66406, 0x20B60608};
    uint32_t outMt4_RPN1[] = {0x40260006,0x10000000};
    testRun_umpToM2(" Test 6 MT 2 RPN 0x6 no 38 : ", inMt2_RPN1, 3, outMt4_RPN1,2);

    uint32_t inMt2_RPN2[] = {0x20B66500, 0x20B66406, 0x20B60608, 0x20B62600};
    testRun_umpToM2(" Test 6 MT 2 RPN 0x6 with 38 : ", inMt2_RPN2, 4, outMt4_RPN1,2);

    uint32_t inMt2_RPN3[] = {0x20B66520, 0x20B66406, 0x20B60608, 0x20B60609, 0x20B607EE};
    uint32_t outMt2_RPN3[] = {0x40262006,0x10000000,0x40262006,0x12000000,0x40b60700,0xdd75d75d};
    testRun_umpToM2(" Test 6 MT 2 RPN 0x2006 no 38 twice followed by a Volume CC : ",
        inMt2_RPN3, 5, outMt2_RPN3,6);

    uint32_t inMt2_RPN4[] = {0x20B66520, 0x20B66406, 0x20B60608, 0x20B62601, 0x20B60609 , 0x20B62602};
    uint32_t outMt2_RPN4[] = {0x40262006,0x10040000,0x40262006,0x12080000};
    testRun_umpToM2(" Test 6 MT 2 RPN 0x2006 with 38 twice  : ",
        inMt2_RPN4, 6, outMt2_RPN4,4);

    //***** UMP Meesage Create *************
    printf("UMP Message Create \n");
    uint32_t inUmp1[] = {UMPMessage::mt0NOOP()};
    uint32_t outUmp1[] = {0x00000000};
    testRun_umpToump(" UMP NOOP : ", inUmp1,  1, outUmp1);

    uint32_t inUmp2[] = {UMPMessage::mt1TimingClock(8)};
    uint32_t outUmp2[] = {0x18f80000};
    testRun_umpToump(" UMP Timing Clock : ", inUmp2,  1, outUmp2);

    //***** Channel Voice Processing *****
    printf("UMP Processor Channel Voice \n");
    umpProcessor cvmProc;
    cvmProc.refpoint = nullptr;
    umpCVM receivedCVM;
    uint32_t cvmCount = 0;
    cvmProc.setCVM([&](struct umpCVM mess){
        receivedCVM = mess;
        cvmCount++;
    });

    cvmProc.processUMP(UMPMessage::mt2PolyPressure(3, 5, 60, 127));
    passFail(cvmCount, 1);
    passFail(receivedCVM.messageType, UMP_M1CVM);
    passFail(receivedCVM.umpGroup, 3);
    passFail(receivedCVM.status, KEY_PRESSURE);
    passFail(receivedCVM.channel, 5);
    passFail(receivedCVM.note, 60);
    passFail(receivedCVM.value, 0xFFFFFFFF);
    printf(" MT2 Poly Pressure receive\n");

    auto cvmMt4Note = UMPMessage::mt4NoteOn(2, 3, 64, 0x4567, 2, 0x89AB);
    cvmProc.processUMP(cvmMt4Note[0]);
    passFail(cvmCount, 1);
    cvmProc.processUMP(cvmMt4Note[1]);
    passFail(cvmCount, 2);
    passFail(receivedCVM.messageType, UMP_M2CVM);
    passFail(receivedCVM.umpGroup, 2);
    passFail(receivedCVM.status, NOTE_ON);
    passFail(receivedCVM.channel, 3);
    passFail(receivedCVM.note, 64);
    passFail(receivedCVM.value, 0x4567);
    passFail(receivedCVM.bank, 2);
    passFail(receivedCVM.index, 0x89AB);
    printf(" MT4 Note On receive\n");

    uint8_t unknownLength = 0;
    uint32_t unknownFirstWord = 0;
    cvmProc.setUnknownUMP([&](uint32_t * ump, uint8_t length){
        unknownFirstWord = ump[0];
        unknownLength = length;
    });
    cvmProc.processUMP(0x23000000);
    passFail(unknownLength, 1);
    passFail(unknownFirstWord, 0x23000000);
    printf(" MT2 unknown message length\n");

    //***** Flex Data (MT=0xD) *************
    printf("Flex Data MT=0xD Create \n");

    auto tempo = UMPMessage::mtDFlexTempo(0, 0, 0, 500000000);
    uint32_t inTempo[] = {tempo[0], tempo[1], tempo[2], tempo[3]};
    uint32_t outTempo[] = {0xd0000000, 0x1dcd6500, 0x00000000, 0x00000000};
    testRun_umpToump(" mtDFlexTempo 120bpm : ", inTempo, 4, outTempo);

    auto keysig = UMPMessage::mtDFlexKeySig(0, 0, 0, 2, 0);
    uint32_t inKeySig[] = {keysig[0], keysig[1], keysig[2], keysig[3]};
    uint32_t outKeySig[] = {0xd0000005, 0x02000000, 0x00000000, 0x00000000};
    testRun_umpToump(" mtDFlexKeySig D major (2 sharps) : ", inKeySig, 4, outKeySig);

    auto timesig = UMPMessage::mtDFlexTimeSig(0, 0, 0, 4, 2, 8);
    uint32_t inTimeSig[] = {timesig[0], timesig[1], timesig[2], timesig[3]};
    uint32_t outTimeSig[] = {0xd0000001, 0x04020800, 0x00000000, 0x00000000};
    testRun_umpToump(" mtDFlexTimeSig 4/4 : ", inTimeSig, 4, outTimeSig);

    auto chord = UMPMessage::mtDFlexChord(0, 0, 0, 0,0,1, 0,0,0,0, 0,0,0,0, 0,0,0, 0,0,0,0);
    uint32_t inChord[] = {chord[0], chord[1], chord[2], chord[3]};
    uint32_t outChord[] = {0xd0000006, 0x00010000, 0x00000000, 0x00000000};
    testRun_umpToump(" mtDFlexChord C major no bass : ", inChord, 4, outChord);

    // Flex Data with addrs=1 (Group) — verifies bits 21-20
    auto keysigGrp = UMPMessage::mtDFlexKeySig(0, 1, 0, 2, 0);
    uint32_t inKeySigGrp[] = {keysigGrp[0], keysigGrp[1], keysigGrp[2], keysigGrp[3]};
    uint32_t outKeySigGrp[] = {0xd0100005, 0x02000000, 0x00000000, 0x00000000};
    testRun_umpToump(" mtDFlexKeySig addrs=Group : ", inKeySigGrp, 4, outKeySigGrp);

    // Flex Data with form=1 (Start) — verifies bits 23-22
    uint8_t perfText[] = {'H', 'i'};
    auto perf = UMPMessage::mtDFlexPerformance(1, 1, 0, 5, 0, perfText, 2);
    uint32_t inPerf[] = {perf[0], perf[1], perf[2], perf[3]};
    uint32_t outPerf[] = {0xd1450100, 0x48690000, 0x00000000, 0x00000000};
    testRun_umpToump(" mtDFlexPerformance form=Start ch=5 : ", inPerf, 4, outPerf);

    // Flex Data with form=3 (End), addrs=1, ch=9 — exercises all bit fields
    uint8_t lyricText[] = {'!', '!'};
    auto lyric = UMPMessage::mtDFlexLyric(2, 3, 1, 9, 0, lyricText, 2);
    uint32_t inLyric[] = {lyric[0], lyric[1], lyric[2], lyric[3]};
    uint32_t outLyric[] = {0xd2d90200, 0x21210000, 0x00000000, 0x00000000};
    testRun_umpToump(" mtDFlexLyric form=End addrs=Group ch=9 : ", inLyric, 4, outLyric);

    //***** Flex Data Roundtrip (create -> processUMP -> callback) *************
    printf("Flex Data Roundtrip \n");

    umpProcessor proc;

    // Roundtrip: FlexTempo
    uint32_t rtTempoVal = 0;
    proc.setFlexTempo([&](struct umpFlexData mess, uint32_t num10nsPQN){
        rtTempoVal = num10nsPQN;
    });
    auto rtTempo = UMPMessage::mtDFlexTempo(0, 0, 0, 500000000);
    for(int i=0; i<4; i++) proc.processUMP(rtTempo[i]);
    passFail(rtTempoVal, 500000000);
    printf(" FlexTempo roundtrip\n");

    // Roundtrip: FlexKeySig
    uint8_t rtSharpFlats = 0, rtTonic = 0;
    proc.setFlexKeySig([&](struct umpFlexData mess, uint8_t sf, uint8_t t){
        rtSharpFlats = sf;
        rtTonic = t;
    });
    auto rtKeySig = UMPMessage::mtDFlexKeySig(0, 0, 0, 3, 5);
    for(int i=0; i<4; i++) proc.processUMP(rtKeySig[i]);
    passFail(rtSharpFlats, 3);
    passFail(rtTonic, 5);
    printf(" FlexKeySig roundtrip\n");

    // Roundtrip: FlexTimeSig
    uint8_t rtNum = 0, rtDenom = 0, rtN32 = 0;
    proc.setFlexTimeSig([&](struct umpFlexData mess, uint8_t n, uint8_t d, uint8_t n32){
        rtNum = n; rtDenom = d; rtN32 = n32;
    });
    auto rtTimeSig = UMPMessage::mtDFlexTimeSig(0, 0, 0, 6, 3, 16);
    for(int i=0; i<4; i++) proc.processUMP(rtTimeSig[i]);
    passFail(rtNum, 6);
    passFail(rtDenom, 3);
    passFail(rtN32, 16);
    printf(" FlexTimeSig roundtrip\n");

    // Roundtrip: FlexChord — exercises all 18 chord parameters + verifies baAlt2Deg fix
    uint8_t rtChShrpFlt=0, rtChTonic=0, rtChType=0;
    uint8_t rtChAlt1T=0, rtChAlt1D=0, rtChAlt2T=0, rtChAlt2D=0;
    uint8_t rtChAlt3T=0, rtChAlt3D=0, rtChAlt4T=0, rtChAlt4D=0;
    uint8_t rtBaShrpFlt=0, rtBaTonic=0, rtBaType=0;
    uint8_t rtBaAlt1T=0, rtBaAlt1D=0, rtBaAlt2T=0, rtBaAlt2D=0;
    proc.setFlexChord([&](struct umpFlexData mess,
        uint8_t a, uint8_t b, uint8_t c,
        uint8_t d, uint8_t e, uint8_t f, uint8_t g,
        uint8_t h, uint8_t i, uint8_t j, uint8_t k,
        uint8_t l, uint8_t m, uint8_t n,
        uint8_t o, uint8_t p, uint8_t q, uint8_t r){
        rtChShrpFlt=a; rtChTonic=b; rtChType=c;
        rtChAlt1T=d; rtChAlt1D=e; rtChAlt2T=f; rtChAlt2D=g;
        rtChAlt3T=h; rtChAlt3D=i; rtChAlt4T=j; rtChAlt4D=k;
        rtBaShrpFlt=l; rtBaTonic=m; rtBaType=n;
        rtBaAlt1T=o; rtBaAlt1D=p; rtBaAlt2T=q; rtBaAlt2D=r;
    });
    // Use distinct non-zero values for every parameter to catch any mix-up
    auto rtChord = UMPMessage::mtDFlexChord(0, 0, 0,
        2, 3, 0x15,       // chShrpFlt=2, chTonic=3(Eb), chType=0x15
        1, 2, 3, 4,       // alt1-2
        5, 6, 7, 8,       // alt3-4
        9, 10, 0x20,      // baShrpFlt=9, baTonic=10, baType=0x20
        11, 12, 13, 14);  // baAlt1-2
    for(int i=0; i<4; i++) proc.processUMP(rtChord[i]);
    passFail(rtChShrpFlt, 2); passFail(rtChTonic, 3); passFail(rtChType, 0x15);
    passFail(rtChAlt1T, 1); passFail(rtChAlt1D, 2);
    passFail(rtChAlt2T, 3); passFail(rtChAlt2D, 4);
    passFail(rtChAlt3T, 5); passFail(rtChAlt3D, 6);
    passFail(rtChAlt4T, 7); passFail(rtChAlt4D, 8);
    passFail(rtBaShrpFlt, 9); passFail(rtBaTonic, 10); passFail(rtBaType, 0x20);
    passFail(rtBaAlt1T, 11); passFail(rtBaAlt1D, 12);
    passFail(rtBaAlt2T, 13); passFail(rtBaAlt2D, 14);
    printf(" FlexChord roundtrip (18 params)\n");

    // Roundtrip: FlexPerformance with form verification
    uint8_t rtPerfForm = 0xFF;
    uint8_t rtPerfData[12] = {};
    uint8_t rtPerfLen = 0;
    proc.setFlexPerformance([&](struct umpFlexData mess, uint8_t* data, uint8_t len){
        rtPerfForm = mess.form;
        rtPerfLen = len;
        for(int i=0; i<len && i<12; i++) rtPerfData[i] = data[i];
    });
    uint8_t rtPerfText[] = {'T','e','s','t'};
    auto rtPerf = UMPMessage::mtDFlexPerformance(0, 0, 0, 0, 0, rtPerfText, 4);
    for(int i=0; i<4; i++) proc.processUMP(rtPerf[i]);
    passFail(rtPerfForm, 0);
    passFail(rtPerfLen, 4);
    passFail(rtPerfData[0], 'T');
    passFail(rtPerfData[1], 'e');
    passFail(rtPerfData[2], 's');
    passFail(rtPerfData[3], 't');
    printf(" FlexPerformance roundtrip\n");

    //***** Per-Note Expression *************
    printf("Per-Note Expression Create \n");

    auto pnpb = UMPMessage::mt4PerNotePitchBend(0, 0, 60, 0x80000000);
    uint32_t inPNPB[] = {pnpb[0], pnpb[1]};
    uint32_t outPNPB[] = {0x40603c00, 0x80000000};
    testRun_umpToump(" mt4PerNotePitchBend note=60 center : ", inPNPB, 2, outPNPB);

    auto pncc = UMPMessage::mt4PerNoteCC(0, 0, 60, 74, 0xFFFFFFFF);
    uint32_t inPNCC[] = {pncc[0], pncc[1]};
    uint32_t outPNCC[] = {0x40103c4a, 0xffffffff};
    testRun_umpToump(" mt4PerNoteCC note=60 CC74 max : ", inPNCC, 2, outPNCC);

    //***** Per-Note Roundtrip *************
    printf("Per-Note Roundtrip \n");

    uint8_t rtPNNote = 0;
    uint32_t rtPNValue = 0;
    uint8_t rtPNStatus = 0;
    proc.setCVM([&](struct umpCVM mess){
        rtPNNote = mess.note;
        rtPNValue = mess.value;
        rtPNStatus = mess.status;
    });

    auto rtPNPB = UMPMessage::mt4PerNotePitchBend(0, 0, 60, 0x80000000);
    for(int i=0; i<2; i++) proc.processUMP(rtPNPB[i]);
    passFail(rtPNNote, 60);
    passFail(rtPNValue, 0x80000000);
    passFail(rtPNStatus, PITCH_BEND_PERNOTE);
    printf(" PerNotePitchBend roundtrip\n");

    auto rtPNCC = UMPMessage::mt4PerNoteCC(0, 3, 48, 74, 0xABCD1234);
    for(int i=0; i<2; i++) proc.processUMP(rtPNCC[i]);
    passFail(rtPNNote, 48);
    passFail(rtPNValue, 0xABCD1234);
    printf(" PerNoteCC roundtrip\n");

    // mt4PerNoteRPN: group=1, ch=2, note=64, index=5 (RPN bank 0), value=0x12345678
    // word0: MT=4 group=1 status=0x00(RPN_PERNOTE) ch=2 note=64 index=5
    //        0x41024005
    auto pnrpn = UMPMessage::mt4PerNoteRPN(1, 2, 64, 5, 0x12345678);
    uint32_t inPNRPN[] = {pnrpn[0], pnrpn[1]};
    uint32_t outPNRPN[] = {0x41024005, 0x12345678};
    testRun_umpToump(" mt4PerNoteRPN note=64 idx=5 : ", inPNRPN, 2, outPNRPN);

    // mt4PerNoteManage: group=0, ch=0, note=60, optionFlags=3 (detach+reset)
    // word0: MT=4 group=0 status=0xF0(PERNOTE_MANAGE) ch=0 note=60 flags=3
    //        0x40F03c03
    auto pnman = UMPMessage::mt4PerNoteManage(0, 0, 60, 3);
    uint32_t inPNMan[] = {pnman[0], pnman[1]};
    uint32_t outPNMan[] = {0x40f03c03, 0x00000000};
    testRun_umpToump(" mt4PerNoteManage note=60 flags=3 : ", inPNMan, 2, outPNMan);

    //***** Flex Metronome Roundtrip *************
    printf("Flex Metronome Roundtrip \n");

    uint8_t rtMetClk = 0, rtMetAcc1 = 0, rtMetAcc2 = 0, rtMetAcc3 = 0;
    uint8_t rtMetSub1 = 0, rtMetSub2 = 0;
    proc.setFlexMetronome([&](struct umpFlexData mess, uint8_t numClkpPriCli,
                              uint8_t bAccP1, uint8_t bAccP2, uint8_t bAccP3,
                              uint8_t numSubDivCli1, uint8_t numSubDivCli2){
        (void) mess;
        rtMetClk  = numClkpPriCli;
        rtMetAcc1 = bAccP1;
        rtMetAcc2 = bAccP2;
        rtMetAcc3 = bAccP3;
        rtMetSub1 = numSubDivCli1;
        rtMetSub2 = numSubDivCli2;
    });

    auto rtMet = UMPMessage::mtDFlexMetronome(0, 0, 0, 24, 2, 1, 0, 4, 3);
    for(int i=0; i<4; i++) proc.processUMP(rtMet[i]);
    passFail(rtMetClk,  24);
    passFail(rtMetAcc1, 2);
    passFail(rtMetAcc2, 1);
    passFail(rtMetAcc3, 0);
    passFail(rtMetSub1, 4);
    passFail(rtMetSub2, 3);
    printf(" FlexMetronome roundtrip\n");

    //***** MDS Roundtrip (create -> processUMP -> callback) *******************
    printf("MDS Roundtrip \n");
    umpProcessor mdsProc;

    // Capture slots
    uint8_t  mdsH_mds = 255, mdsH_group = 255;
    uint16_t mdsH_numBytes = 0, mdsH_totalChunks = 0, mdsH_chunkNo = 0;
    uint16_t mdsH_manu = 0, mdsH_dev = 0, mdsH_sub1 = 0, mdsH_sub2 = 0;
    mdsProc.setMDSHeaderNotify([&](uint8_t group, uint8_t mds, uint16_t numBytes,
        uint16_t totalChunks, uint16_t chunkNo, uint16_t manu, uint16_t dev,
        uint16_t sub1, uint16_t sub2){
        mdsH_group = group; mdsH_mds = mds; mdsH_numBytes = numBytes;
        mdsH_totalChunks = totalChunks; mdsH_chunkNo = chunkNo;
        mdsH_manu = manu; mdsH_dev = dev; mdsH_sub1 = sub1; mdsH_sub2 = sub2;
    });

    // Header round-trip: mds id comes from word[0], not totalChunks low nibble
    auto rtMdsH = UMPMessage::mt5MDSHeader(2, 5, 0x00AB, 0x0031, 0x0007,
                                           0x1234, 0x5678, 0x9ABC, 0xDEF0);
    for(int i=0; i<4; i++) mdsProc.processUMP(rtMdsH[i]);
    passFail(mdsH_mds, 5);
    passFail(mdsH_group, 2);
    passFail(mdsH_numBytes, 0x00AB);
    passFail(mdsH_totalChunks, 0x0031);
    passFail(mdsH_chunkNo, 0x0007);
    passFail(mdsH_manu, 0x1234);
    passFail(mdsH_dev, 0x5678);
    passFail(mdsH_sub1, 0x9ABC);
    passFail(mdsH_sub2, 0xDEF0);
    printf(" MDS Header roundtrip\n");

    // Payload round-trip: both callbacks registered (payload dispatch needs the header pointer set)
    uint8_t mdsP_mds = 255, mdsP_group = 255, mdsP_len = 0;
    uint8_t mdsP_data[14] = {0};
    mdsProc.setMDSPayloadNotify([&](uint8_t group, uint8_t mds, uint8_t* data,
        uint8_t dataLength){
        mdsP_group = group; mdsP_mds = mds; mdsP_len = dataLength;
        for(uint8_t k=0; k<dataLength && k<14; k++) mdsP_data[k] = data[k];
    });
    uint8_t payload14[14] = {10,11,12,13,14,15,16,17,18,19,20,21,22,23};
    auto rtMdsP = UMPMessage::mt5MDSPayload(2, 5, payload14, 14);
    for(int i=0; i<4; i++) mdsProc.processUMP(rtMdsP[i]);
    passFail(mdsP_mds, 5);
    passFail(mdsP_group, 2);
    passFail(mdsP_len, 14);
    for(uint8_t k=0; k<14; k++) passFail(mdsP_data[k], payload14[k]);
    printf(" MDS Payload roundtrip\n");

    // Payload fires with only the payload callback registered
    umpProcessor mdsProcB;
    uint8_t only_mds = 255;
    mdsProcB.setMDSPayloadNotify([&](uint8_t group, uint8_t mds, uint8_t* data,
        uint8_t dataLength){ (void)group;(void)data;(void)dataLength; only_mds = mds; });
    auto rtMdsP2 = UMPMessage::mt5MDSPayload(0, 7, payload14, 14);
    for(int i=0; i<4; i++) mdsProcB.processUMP(rtMdsP2[i]);
    passFail(only_mds, 7);
    printf(" MDS Payload guard\n");

    //***** Running status cancelled by System Common / SysEx **********
    printf("Running status cancellation \n");

    // RS-1: System Common (SPP, F2) cancels running status.
    umpToBytestream rc;
    rc.enableRunningStatus = true;
    uint8_t rcOut[32]; int rcLen = 0;
    uint32_t rcCC1 = UMPMessage::mt2CC(0, 0, 7, 0);       // B0 07 00
    uint32_t rcSPP = UMPMessage::mt1SPP(0, 100);          // F2 64 00
    uint32_t rcCC2 = UMPMessage::mt2CC(0, 0, 7, 0);       // must re-emit B0
    rc.UMPStreamParse(rcCC1); while(rc.availableBS()) rcOut[rcLen++]=rc.readBS();
    rc.UMPStreamParse(rcSPP); while(rc.availableBS()) rcOut[rcLen++]=rc.readBS();
    rc.UMPStreamParse(rcCC2); while(rc.availableBS()) rcOut[rcLen++]=rc.readBS();
    passFail(rcLen, 9);          // 3 + 3 + 3 (status re-emitted after F2)
    passFail(rcOut[6], 0xB0);
    printf(" RS-1 System Common cancels running status\n");

    // RS-2: System Exclusive cancels running status.
    umpToBytestream rx;
    rx.enableRunningStatus = true;
    uint8_t rxOut[32]; int rxLen = 0;
    uint32_t rxCC1 = UMPMessage::mt2CC(0, 0, 7, 0);       // B0 07 00
    auto rxSx = UMPMessage::mt3Sysex7(0, 0, 2, {0xAA,0xBB,0,0,0,0}); // F0 2A 3B F7
    uint32_t rxCC2 = UMPMessage::mt2CC(0, 0, 7, 0);       // must re-emit B0
    rx.UMPStreamParse(rxCC1); while(rx.availableBS()) rxOut[rxLen++]=rx.readBS();
    for(int i=0;i<2;i++){ rx.UMPStreamParse(rxSx[i]); while(rx.availableBS()) rxOut[rxLen++]=rx.readBS(); }
    rx.UMPStreamParse(rxCC2); while(rx.availableBS()) rxOut[rxLen++]=rx.readBS();
    passFail(rxLen, 10);         // 3 + 4 + 3 (status re-emitted after SysEx)
    passFail(rxOut[7], 0xB0);
    printf(" RS-2 SysEx cancels running status\n");

    // RS-3: Real Time (F8 clock) does NOT cancel running status (regression guard).
    umpToBytestream rt;
    rt.enableRunningStatus = true;
    uint8_t rtOut[32]; int rtLen = 0;
    uint32_t rtCC1 = UMPMessage::mt2CC(0, 0, 7, 0);       // B0 07 00
    uint32_t rtClk = UMPMessage::mt1TimingClock(0);       // F8 (real time)
    uint32_t rtCC2 = UMPMessage::mt2CC(0, 0, 7, 0);       // status stays elided
    rt.UMPStreamParse(rtCC1); while(rt.availableBS()) rtOut[rtLen++]=rt.readBS();
    rt.UMPStreamParse(rtClk); while(rt.availableBS()) rtOut[rtLen++]=rt.readBS();
    rt.UMPStreamParse(rtCC2); while(rt.availableBS()) rtOut[rtLen++]=rt.readBS();
    passFail(rtLen, 6);          // 3 + 1 + 2 (status elided, real time did not cancel)
    passFail(rtOut[3], 0xF8);
    passFail(rtOut[4], 0x07);    // no status byte: running status preserved
    printf(" RS-3 Real Time preserves running status\n");

    //***** Channel Voice Processing *****
    printf("UMP Processor Channel Voice \n");
    umpProcessor losslessProc;
    losslessProc.refpoint = nullptr;
    umpM1CVM receivedM1CVM;
    uint32_t losslessCount = 0;
    uint32_t legacyCount = 0;
    umpCVM receivedLegacyCVM;
    losslessProc.setM1CVM([&](struct umpM1CVM mess){
        receivedM1CVM = mess;
        losslessCount++;
    });
    losslessProc.setCVM([&](struct umpCVM mess){
        receivedLegacyCVM = mess;
        legacyCount++;
    });

    losslessProc.processUMP(UMPMessage::mt2NoteOn(4, 6, 60, 73));
    passFail(losslessCount, 1);
    passFail(legacyCount, 0);
    passFail(receivedM1CVM.umpGroup, 4);
    passFail(receivedM1CVM.status, NOTE_ON);
    passFail(receivedM1CVM.channel, 6);
    passFail(receivedM1CVM.data1, 60);
    passFail(receivedM1CVM.data2, 73);
    printf(" MT2 lossless Note On receive\n");

    losslessProc.processUMP(UMPMessage::mt2CC(1, 2, 74, 99));
    passFail(losslessCount, 2);
    passFail(legacyCount, 0);
    passFail(receivedM1CVM.status, CC);
    passFail(receivedM1CVM.data1, 74);
    passFail(receivedM1CVM.data2, 99);
    printf(" MT2 lossless CC receive\n");

    losslessProc.processUMP(UMPMessage::mt2ProgramChange(3, 4, 41));
    passFail(losslessCount, 3);
    passFail(legacyCount, 0);
    passFail(receivedM1CVM.status, PROGRAM_CHANGE);
    passFail(receivedM1CVM.data1, 41);
    passFail(receivedM1CVM.data2, 0);
    printf(" MT2 lossless Program Change receive\n");

    losslessProc.processUMP(UMPMessage::mt2PitchBend(5, 7, (0x45 << 7) + 0x23));
    passFail(losslessCount, 4);
    passFail(legacyCount, 0);
    passFail(receivedM1CVM.status, PITCH_BEND);
    passFail(receivedM1CVM.data1, 0x23);
    passFail(receivedM1CVM.data2, 0x45);
    printf(" MT2 lossless Pitch Bend receive\n");

    auto losslessMt4 = UMPMessage::mt4NoteOn(0, 1, 62, 0x2345, 0, 0);
    losslessProc.processUMP(losslessMt4[0]);
    losslessProc.processUMP(losslessMt4[1]);
    passFail(losslessCount, 4);
    passFail(legacyCount, 1);
    passFail(receivedLegacyCVM.messageType, UMP_M2CVM);
    passFail(receivedLegacyCVM.value, 0x2345);
    printf(" MT4 legacy CVM receive with lossless callback\n");

    losslessProc.clearUMP();
    losslessProc.processUMP(UMPMessage::mt2NoteOff(2, 3, 64, 55));
    passFail(losslessCount, 5);
    passFail(legacyCount, 1);
    passFail(receivedM1CVM.status, NOTE_OFF);
    passFail(receivedM1CVM.data2, 55);
    printf(" MT2 lossless callback after clearUMP\n");

    umpProcessor legacyProc;
    legacyProc.refpoint = nullptr;
    uint32_t fallbackCount = 0;
    umpCVM fallbackCVM;
    legacyProc.setCVM([&](struct umpCVM mess){
        fallbackCVM = mess;
        fallbackCount++;
    });
    legacyProc.processUMP(UMPMessage::mt2NoteOn(1, 2, 65, 0x45));
    passFail(fallbackCount, 1);
    passFail(fallbackCVM.messageType, UMP_M1CVM);
    passFail(fallbackCVM.umpGroup, 1);
    passFail(fallbackCVM.channel, 2);
    passFail(fallbackCVM.note, 65);
    passFail(fallbackCVM.value, M2Utils::scaleUp(0x45, 7, 16));
    printf(" MT2 legacy fallback receive\n");

    //***** MIDI-CI Tests *************
    runMIDICITests();

    ///****************************
    printf("Tests Passed: %d    Failed : %d\n",testPassed, testFailed);

}