/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401eec thunk_FUN_004454e0
 * Signature and identifiers may be inferred. Body: 00401eec-00401ef0
 * Decompiler message: 
 */

void thunk_FUN_004454e0(int param_1,short *param_2,byte param_3)

{
  int iVar1;
  byte *pbVar2;
  byte *pbVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  
  iVar5 = 0;
  pbVar2 = (byte *)(param_2 + 1);
  if (*param_2 != 0) {
    param_2 = (short *)((ushort)(*param_2 - 1) + 1);
    do {
      iVar5 = iVar5 + (uint)*pbVar2;
      uVar4 = (uint)pbVar2[1];
      pbVar2 = pbVar2 + 2;
      if (uVar4 == 0) {
        uVar4 = 0x100;
      }
      if (uVar4 != 0) {
        iVar1 = iVar5 * 4;
        iVar5 = iVar5 + uVar4;
        pcVar6 = (char *)(param_1 + 9 + iVar1);
        do {
          pcVar6[1] = *pbVar2 << (param_3 & 0x1f);
          pbVar3 = pbVar2 + 2;
          *pcVar6 = pbVar2[1] << (param_3 & 0x1f);
          pbVar2 = pbVar2 + 3;
          uVar4 = uVar4 - 1;
          pcVar6[-1] = *pbVar3 << (param_3 & 0x1f);
          pcVar6[2] = -1;
          pcVar6 = pcVar6 + 4;
        } while (uVar4 != 0);
      }
      param_2 = (short *)((int)param_2 + -1);
    } while (param_2 != (short *)0x0);
  }
  return;
}

