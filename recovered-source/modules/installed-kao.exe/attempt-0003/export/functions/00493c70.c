/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00493c70 reviewed_ilt_target_00493c70
 * Signature and identifiers may be inferred. Body: 00493c70-00493d97
 * Decompiler message: 
 */

void reviewed_ilt_target_00493c70
               (float param_1,float param_2,float param_3,float param_4,float param_5,
               undefined4 param_6)

{
  float *pfVar1;
  int iVar2;
  float *pfVar3;
  float afStack_a0 [16];
  float fStack_60;
  float fStack_5c;
  float fStack_40;
  float fStack_3c;
  float afStack_20 [8];
  
  (*DAT_005ccda8)(3,param_6);
  afStack_a0[0] = param_1 * (float)DAT_00632c88 * 0.0015625;
  afStack_a0[1] = param_2 * (float)DAT_00628c74 * 0.0020833334;
  fStack_60 = (param_1 + param_3) * (float)DAT_00632c88 * 0.0015625;
  fStack_5c = (param_2 + param_4) * (float)DAT_00628c74 * 0.0020833334;
  fStack_3c = fStack_5c;
  pfVar1 = afStack_a0 + 2;
  afStack_a0[8] = fStack_60;
  iVar2 = 4;
  afStack_a0[9] = afStack_a0[1];
  fStack_40 = afStack_a0[0];
  do {
    pfVar1[4] = param_5;
    *pfVar1 = DAT_004de6b8;
    pfVar1[1] = DAT_004de6bc;
    pfVar1[5] = 0.0;
    pfVar1[2] = 0.0;
    pfVar1[3] = 0.0;
    pfVar1 = pfVar1 + 8;
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  pfVar1 = afStack_a0;
  pfVar3 = afStack_20;
  for (iVar2 = 8; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar3 = *pfVar1;
    pfVar1 = pfVar1 + 1;
    pfVar3 = pfVar3 + 1;
  }
  reviewed_ilt_target_0043a6c0(afStack_a0,5);
  return;
}

