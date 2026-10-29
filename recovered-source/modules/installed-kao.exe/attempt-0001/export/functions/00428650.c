/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00428650 FUN_00428650
 * Signature and identifiers may be inferred. Body: 00428650-00428697
 * Decompiler message: 
 */

void FUN_00428650(short param_1,short *param_2,uint param_3)

{
  short sVar1;
  short sVar2;
  uint uVar3;
  
  sVar1 = *param_2;
  sVar2 = param_1 - sVar1;
  uVar3 = (int)sVar2 >> 0x1f;
  if (((int)sVar2 ^ uVar3) - uVar3 <= param_3) {
    *param_2 = param_1;
    return;
  }
  if (0 < sVar2) {
    *param_2 = sVar1 + (short)param_3;
    return;
  }
  if (sVar2 < 0) {
    *param_2 = sVar1 - (short)param_3;
  }
  return;
}

