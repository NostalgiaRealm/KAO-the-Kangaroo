// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004015e1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00493ab0(float param_1,float param_2,float param_3,float param_4,float param_5,
                       undefined4 param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9,
                       undefined4 param_10)

{
  float *pfVar1;
  int iVar2;
  float fStack_80;
  float fStack_7c;
  float afStack_78 [10];
  undefined4 uStack_50;
  undefined4 uStack_4c;
  float fStack_40;
  float fStack_3c;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  float fStack_20;
  float fStack_1c;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  (*DAT_005ccda8)(3,param_6);
  afStack_78[2] = (float)param_7;
  afStack_78[3] = (float)param_8;
  fStack_80 = param_1 * (float)DAT_00632c88 * (float)_DAT_004c7d90;
  uStack_50 = param_9;
  uStack_4c = param_8;
  fStack_7c = param_2 * (float)DAT_00628c74 * (float)_DAT_004c7d80;
  uStack_10 = param_9;
  uStack_30 = param_7;
  afStack_78[6] = (param_1 + param_3) * (float)DAT_00632c88 * (float)_DAT_004c7d90;
  uStack_c = param_10;
  uStack_2c = param_10;
  fStack_3c = (param_2 + param_4) * (float)DAT_00628c74 * (float)_DAT_004c7d80;
  pfVar1 = afStack_78;
  iVar2 = 4;
  afStack_78[7] = fStack_7c;
  fStack_40 = fStack_80;
  fStack_20 = afStack_78[6];
  fStack_1c = fStack_3c;
  do {
    pfVar1[4] = param_5;
    *pfVar1 = DAT_004de6b8;
    pfVar1[1] = DAT_004de6bc;
    pfVar1[5] = 0.0;
    pfVar1 = pfVar1 + 8;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  thunk_FUN_0043a3f0(&fStack_80,4);
  return;
}


