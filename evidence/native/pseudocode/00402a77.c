// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402a77

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00474910(void)

{
  int iVar1;
  undefined4 uStack_28;
  float fStack_24;
  undefined4 uStack_20;
  undefined1 auStack_1c [16];
  int iStack_c;
  
  if (DAT_00578de0 == 0) {
    fStack_24 = DAT_00578d28 + _DAT_004c7134;
    uStack_28 = DAT_00578d24;
    DAT_005ab2a4 = DAT_005ab2a0;
    uStack_20 = DAT_00578d2c;
    iVar1 = thunk_FUN_00444d60(&uStack_28,auStack_1c,1,0);
    if ((iVar1 == 0) || (DAT_005ab2a0 = 0, (float)_DAT_004c71f0 < ABS(fStack_24 - DAT_00578d28))) {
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
    uStack_28 = *(undefined4 *)(DAT_00578de0 + 0x178);
    fStack_24 = *(float *)(DAT_00578de0 + 0x17c) + _DAT_004c7134;
    uStack_20 = *(undefined4 *)(DAT_00578de0 + 0x180);
    iVar1 = thunk_FUN_00444d60(&uStack_28,auStack_1c,1,0);
    if (iVar1 == 0) {
      DAT_005ab2a0 = 1;
      DAT_005ab298 = 0;
    }
    else {
      if ((((DAT_005ab2a0 == 1) &&
           (*(float *)(DAT_00578de0 + 0x17c) - _DAT_005ab2ac < _DAT_004c7084)) &&
          (DAT_005ab2a8 == 1)) &&
         (ABS(fStack_24 - *(float *)(DAT_00578de0 + 0x17c)) < (float)_DAT_004c7128)) {
        DAT_005ab2a8 = 2;
      }
      _DAT_005ab2ac = *(float *)(DAT_00578de0 + 0x17c);
      if (ABS(fStack_24 - *(float *)(DAT_00578de0 + 0x17c)) <= (float)_DAT_004c74b0) {
        DAT_005ab2a0 = 0;
        DAT_005ab2a8 = 0;
      }
      else {
        DAT_005ab2a0 = 1;
        if (DAT_005ab2a8 == 0) {
          DAT_005ab2a8 = 1;
        }
      }
      DAT_005ab298 = *(byte *)(iStack_c + 0x18) & 1;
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


