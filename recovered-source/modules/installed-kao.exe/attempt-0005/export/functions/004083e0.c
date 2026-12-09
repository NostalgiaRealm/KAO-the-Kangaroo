/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004083e0 reviewed_ilt_target_004083e0
 * Signature and identifiers may be inferred. Body: 004083e0-00408411
 * Decompiler message: 
 */

void reviewed_ilt_target_004083e0(int param_1)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0x2c0) != 0) {
    uVar1 = *(undefined4 *)(param_1 + 0x84 + *(int *)(param_1 + 0x44) * 4);
    *(int *)(param_1 + 0x228) = *(int *)(param_1 + 0x44);
    *(undefined4 *)(param_1 + 0x30) = uVar1;
    *(undefined4 *)(param_1 + 0x34) = *(undefined4 *)(param_1 + 0x48);
    *(undefined4 *)(param_1 + 0x2c0) = 0;
  }
  return;
}

