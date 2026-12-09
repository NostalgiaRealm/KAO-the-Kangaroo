/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004010f0 thunk_FUN_0043e790
 * Signature and identifiers may be inferred. Body: 004010f0-004010f4
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043e790(int param_1,int param_2)

{
  int iVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = DAT_0063575c + param_1 * 0x4c;
  uVar4 = 0;
  if (DAT_00635798 != 0) {
    iVar3 = 0;
    do {
      puVar2 = (uint *)(iVar3 + DAT_00635794);
      if ((((*(float *)(iVar1 + 0x20) < *(float *)(iVar3 + 0x10 + DAT_00635794)) &&
           ((float)puVar2[1] < *(float *)(iVar1 + 0x2c))) &&
          (*(float *)(iVar1 + 0x24) < (float)puVar2[5])) &&
         ((((float)puVar2[2] < *(float *)(iVar1 + 0x30) &&
           (*(float *)(iVar1 + 0x28) < (float)puVar2[6])) &&
          ((float)puVar2[3] < *(float *)(iVar1 + 0x34))))) {
        puVar2[0x19] = (uint)(param_2 == 0);
        *puVar2 = (uint)(param_2 == 0) << 6 | *puVar2 & 0xffffffbf;
      }
      uVar4 = uVar4 + 1;
      iVar3 = iVar3 + 0x200;
    } while (uVar4 < DAT_00635798);
  }
  thunk_FUN_0040f180(iVar1 + 0x20,iVar1 + 0x2c,param_2);
  return 1;
}

