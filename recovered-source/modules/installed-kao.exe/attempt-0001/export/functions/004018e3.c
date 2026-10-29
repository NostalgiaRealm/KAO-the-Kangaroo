/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004018e3 thunk_FUN_00469c50
 * Signature and identifiers may be inferred. Body: 004018e3-004018e7
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00469c50(void)

{
  int iVar1;
  int iVar2;
  short sVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  iVar2 = DAT_00578de0;
  if ((DAT_00578de0 == 0) ||
     (iVar1 = *(int *)(DAT_00578de0 + 0x19c), *(float *)(iVar1 + 0x40c) == 0.0)) {
    DAT_00578d1c = (uint)DAT_00578d1c._2_2_ << 0x10;
    return;
  }
  uVar6 = (ushort)(0x4000 - DAT_00578d1c._2_2_) >> 3;
  fpatan(-(((float10)(float)(&DAT_00628c7c)[uVar6] * (float10)_DAT_00566090 +
           (float10)(float)(&DAT_0062ac7c)[uVar6] * (float10)DAT_00566088) / (float10)DAT_0056608c),
         (float10)1.0);
  sVar3 = __ftol();
  uVar6 = -sVar3 - (short)DAT_00578d1c;
  if (0.0 <= *(float *)(iVar1 + 0x40c)) {
    uVar5 = __ftol();
    DAT_00578d1c = CONCAT22(DAT_00578d1c._2_2_,uVar5);
    *(undefined2 *)(iVar2 + 0x14a) = uVar5;
    return;
  }
  uVar4 = __ftol();
  if ((int)(short)uVar6 < (int)-(uint)uVar4) {
    sVar3 = (short)DAT_00578d1c - uVar4;
    DAT_00578d1c = CONCAT22(DAT_00578d1c._2_2_,sVar3);
    *(short *)(iVar2 + 0x14a) = sVar3;
    return;
  }
  if ((int)(uint)uVar4 < (int)(short)uVar6) {
    uVar6 = uVar4;
  }
  sVar3 = (short)DAT_00578d1c + uVar6;
  DAT_00578d1c = CONCAT22(DAT_00578d1c._2_2_,sVar3);
  *(short *)(iVar2 + 0x14a) = sVar3;
  return;
}

