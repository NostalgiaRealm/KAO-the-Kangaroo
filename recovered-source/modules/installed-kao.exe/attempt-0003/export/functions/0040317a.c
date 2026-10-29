/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040317a thunk_FUN_00433e90
 * Signature and identifiers may be inferred. Body: 0040317a-0040317e
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00433e90(void)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  float *pfVar4;
  
  if ((DAT_0055b1b4 == 0) && (((byte)DAT_00557d3c & 3) == 0)) {
    if ((0.01 < ABS(DAT_0057d768 - _DAT_00525058)) ||
       ((0.01 < ABS(DAT_0057d76c - _DAT_0052505c) || (0.01 < ABS(DAT_0057d770 - _DAT_00525060))))) {
      DAT_00526204 = DAT_00526204 + 1;
      if (0xffeff < DAT_005261f4 + 1U) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x30;
      iVar2 = DAT_005261f4 + 1;
      uVar3 = DAT_005261f4 + 0xd;
      DAT_005261f4 = iVar2;
      if (0xffeff < uVar3) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      pfVar4 = (float *)(DAT_005261ec + DAT_005261f4);
      *pfVar4 = DAT_0057d768;
      pfVar4[1] = DAT_0057d76c;
      pfVar4[2] = DAT_0057d770;
      DAT_005261f4 = DAT_005261f4 + 0xc;
    }
    sVar1 = (short)DAT_0057d774;
    if (sVar1 != DAT_00525864) {
      DAT_00526204 = DAT_00526204 + 1;
      if (0xffeff < DAT_005261f4 + 1U) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x31;
      iVar2 = DAT_005261f4 + 1;
      uVar3 = DAT_005261f4 + 3;
      DAT_005261f4 = iVar2;
      if (0xffeff < uVar3) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(short *)(DAT_005261ec + DAT_005261f4) = sVar1;
      DAT_005261f4 = DAT_005261f4 + 2;
    }
    sVar1 = DAT_0057d774._2_2_;
    if (DAT_0057d774._2_2_ != DAT_00525866) {
      DAT_00526204 = DAT_00526204 + 1;
      if (0xffeff < DAT_005261f4 + 1U) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(undefined1 *)(DAT_005261ec + DAT_005261f4) = 0x32;
      iVar2 = DAT_005261f4 + 1;
      uVar3 = DAT_005261f4 + 3;
      DAT_005261f4 = iVar2;
      if (0xffeff < uVar3) {
        thunk_FUN_0042ec60(s_dw2__buffer_overflow__004d05e8);
      }
      *(short *)(DAT_005261ec + DAT_005261f4) = sVar1;
      DAT_005261f4 = DAT_005261f4 + 2;
    }
  }
  _DAT_00525058 = DAT_0057d768;
  _DAT_0052505c = DAT_0057d76c;
  _DAT_00525060 = DAT_0057d770;
  _DAT_00525864 = DAT_0057d774;
  _DAT_00525868 = DAT_0057d778;
  return;
}

