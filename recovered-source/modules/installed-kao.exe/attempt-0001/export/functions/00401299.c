/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401299 thunk_FUN_004a56a0
 * Signature and identifiers may be inferred. Body: 00401299-0040129d
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004a56a0(void)

{
  ulonglong uVar1;
  float *pfVar2;
  float *pfVar3;
  undefined4 *puVar4;
  uint uVar5;
  float10 fVar6;
  
  uVar5 = 0;
  pfVar2 = (float *)&DAT_00628c7c;
  do {
    uVar1 = (ulonglong)uVar5;
    pfVar3 = pfVar2 + 1;
    uVar5 = uVar5 + 1;
    fVar6 = (float10)fsin((float10)uVar1 * (float10)0.0007669904152862728);
    *pfVar2 = (float)fVar6;
    pfVar2 = pfVar3;
  } while (pfVar3 < &DAT_00630c7c);
  DAT_00628c7c = 0;
  DAT_0062ac7c = 0x3f800000;
  DAT_0062cc7c = 0;
  _DAT_0062ec7c = 0xbf800000;
  puVar4 = &DAT_00630c7c;
  do {
    *puVar4 = puVar4[-0x2000];
    puVar4 = puVar4 + 1;
  } while (puVar4 < &DAT_00632c7c);
  return;
}

