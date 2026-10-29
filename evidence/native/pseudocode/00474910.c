// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00474910

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00474910(void)

{
  int iVar1;
  undefined4 local_28;
  float local_24;
  undefined4 local_20;
  undefined1 local_1c [16];
  int local_c;
  
  if (DAT_00578de0 == 0) {
    local_24 = DAT_00578d28 + _DAT_004c7134;
    local_28 = DAT_00578d24;
    DAT_005ab2a4 = DAT_005ab2a0;
    local_20 = DAT_00578d2c;
    iVar1 = thunk_FUN_00444d60(&local_28,local_1c,1,0);
    if ((iVar1 == 0) || (DAT_005ab2a0 = 0, (float)_DAT_004c71f0 < ABS(local_24 - DAT_00578d28))) {
      DAT_005ab2a0 = 1;
    }
    if (DAT_005ab2b0 != 0) {
      DAT_005ab2b0 = DAT_005ab2b0 + -1;
    }
    if (DAT_005ab2b4 != 0) {
      DAT_005ab2b4 = DAT_005ab2b4 + -1;
    }
  }
  else {
    DAT_005ab29c = DAT_005ab298;
    DAT_005ab2a4 = DAT_005ab2a0;
    local_28 = *(undefined4 *)(DAT_00578de0 + 0x178);
    local_24 = *(float *)(DAT_00578de0 + 0x17c) + _DAT_004c7134;
    local_20 = *(undefined4 *)(DAT_00578de0 + 0x180);
    iVar1 = thunk_FUN_00444d60(&local_28,local_1c,1,0);
    if (iVar1 == 0) {
      DAT_005ab2a0 = 1;
      DAT_005ab298 = 0;
    }
    else {
      if ((((DAT_005ab2a0 == 1) &&
           (*(float *)(DAT_00578de0 + 0x17c) - _DAT_005ab2ac < _DAT_004c7084)) &&
          (DAT_005ab2a8 == 1)) &&
         (ABS(local_24 - *(float *)(DAT_00578de0 + 0x17c)) < (float)_DAT_004c7128)) {
        DAT_005ab2a8 = 2;
      }
      _DAT_005ab2ac = *(float *)(DAT_00578de0 + 0x17c);
      if (ABS(local_24 - *(float *)(DAT_00578de0 + 0x17c)) <= (float)_DAT_004c74b0) {
        DAT_005ab2a0 = 0;
        DAT_005ab2a8 = 0;
      }
      else {
        DAT_005ab2a0 = 1;
        if (DAT_005ab2a8 == 0) {
          DAT_005ab2a8 = 1;
        }
      }
      DAT_005ab298 = *(byte *)(local_c + 0x18) & 1;
    }
    if (DAT_005ab2b0 != 0) {
      DAT_005ab2b0 = DAT_005ab2b0 + -1;
    }
    if (DAT_005ab2b4 != 0) {
      DAT_005ab2b4 = DAT_005ab2b4 + -1;
    }
  }
  if (DAT_005ab2c4 != 0) {
    DAT_005ab2c4 = DAT_005ab2c4 + -1;
  }
  DAT_005ab2b8 = DAT_005ab2c0 - DAT_005ab2bc;
  DAT_005ab2c0 = DAT_005ab2bc;
  DAT_005ab2bc = (uint)DAT_00578d1c._2_2_;
  return;
}


