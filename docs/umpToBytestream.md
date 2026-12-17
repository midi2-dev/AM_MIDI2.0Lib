# umpToBytestream
Class used for translating from UMP to a MIDI 1.0 Bytestream

## Public variables

#### uint8_t group = 0;

Group is set to the current group of the translated UMP


## Common methods
### void UMPStreamParse(uint32_t UMP)
Process incoming UMP's

Keep the converter between calls for the same stream. A non-Real-Time message that interrupts SysEx7 on the same Group closes it with `F7`. The converter ignores late Continue and End packets on that Group until a new Start or Complete. Real-Time messages, groupless messages, and messages on other Groups do not interrupt it. `resetBuffer()` clears this state for all Groups.

### bool availableBS()
Check if there are available Byte Stream bytes available.

### uint8_t readBS()
Return the next byte.

## Example: Using umpToBytestream 

```c++

umpToBytestream UMPConvertForDIN;

int main(){
   ...
    while(1){
        if (isUMPAvailable()) {
            uint32_t ump = get_UMP();
            UMPConvertForDIN.UMPStreamParse(ump);
            while (UMPConvertForDIN.availableBS()) {
                uint8_t byte = UMPConvertForDIN.readBS();
                if (UMPConvertForDIN.group == 0) { //Check if data is on correct group
                    //Write byte to DIN Port
                }
            }
        }
    }
}
```

