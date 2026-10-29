/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00428530 FUN_00428530
 * Signature and identifiers may be inferred. Body: 00428530-004285aa
 * Decompiler message: 
 */

uint FUN_00428530(uint param_1,short param_2,int param_3,uint param_4,int param_5)

{
  int iVar1;
  short sVar2;
  uint uVar3;
  
  sVar2 = param_2 - (short)param_1;
  if (param_5 == 0) {
    return param_1 & 0xffff;
  }
  if (param_5 < 1) {
    if (sVar2 < 0) {
      return param_4 * param_3 + param_1;
    }
    return param_1 - param_4 * param_3;
  }
  param_3 = (param_4 & 0xffff) * param_3;
  uVar3 = (int)sVar2 >> 0x1f;
  iVar1 = ((int)sVar2 ^ uVar3) - uVar3;
  if (iVar1 < param_3) {
    return CONCAT22((short)((uint)iVar1 >> 0x10),param_2);
  }
  if (sVar2 < 0) {
    return param_1 - param_3;
  }
  return param_1 + param_3;
}

