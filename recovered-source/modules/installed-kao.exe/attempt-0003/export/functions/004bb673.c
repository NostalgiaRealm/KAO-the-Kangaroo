/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bb673 FUN_004bb673
 * Signature and identifiers may be inferred. Body: 004bb673-004bb6b7
 * Decompiler message: 
 */

void FUN_004bb673(int param_1,int param_2,byte *param_3)

{
  int *piVar1;
  
  piVar1 = (int *)(param_1 + 0x18 + (param_2 - *(int *)(param_1 + 0x10) >> 0xc) * 8);
  *piVar1 = *piVar1 + (uint)*param_3;
  *param_3 = 0;
  piVar1[1] = 0xf1;
  if ((*piVar1 == 0xf0) && (DAT_00647cbc = DAT_00647cbc + 1, DAT_00647cbc == 0x20)) {
    FUN_004bb55a(0x10);
  }
  return;
}

