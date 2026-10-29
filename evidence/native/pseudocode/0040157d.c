// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040157d

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1
thunk_FUN_00409840(undefined4 param_1,float param_2,undefined4 param_3,float param_4,float param_5,
                  float param_6,int param_7)

{
  float fVar1;
  int iVar2;
  undefined4 uStack_40;
  float fStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  float fStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  float fStack_24;
  undefined4 uStack_20;
  undefined1 auStack_1c [4];
  float fStack_18;
  
  uStack_40 = param_1;
  fStack_3c = param_2;
  uStack_38 = param_3;
  if (param_7 != 0) {
    fStack_24 = param_2;
    uStack_28 = param_1;
    uStack_20 = param_3;
    iVar2 = thunk_FUN_00444d60(&uStack_28,auStack_1c,1,0);
    if (iVar2 == 0) {
      return 2;
    }
    if ((float)_DAT_004c7030 < ABS(fStack_24 - param_2)) {
      return 2;
    }
    if (fStack_18 < (float)_DAT_004c7108) {
      return 2;
    }
  }
  fVar1 = (param_4 + param_5 + param_6) * _DAT_004c7154;
  if (DAT_00566998 != 0) {
    fStack_30 = DAT_00578d28 + _DAT_004c7114;
    uStack_34 = DAT_00578d24;
    uStack_2c = DAT_00578d2c;
    iVar2 = thunk_FUN_00492270(&uStack_40,fVar1,&uStack_34,0x42800000);
    if (iVar2 != 0) {
      return true;
    }
  }
  iVar2 = thunk_FUN_00425240(0,1,&uStack_40,fVar1,1);
  return iVar2 != 0;
}


