/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b9a00 FUN_004b9a00
 * Signature and identifiers may be inferred. Body: 004b9a00-004b9a99
 * Decompiler message: 
 */

int FUN_004b9a00(uint param_1,undefined4 param_2,undefined4 param_3)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  
  if (param_1 < DAT_006495dc) {
    iVar4 = (param_1 & 0x1f) * 8;
    if ((*(byte *)((&DAT_006494a0)[(int)param_1 >> 5] + 4 + iVar4) & 1) != 0) {
      iVar2 = FUN_004be4a1(param_1);
      if (iVar2 == -1) {
        DAT_00647bbc = 9;
        return -1;
      }
      uVar5 = 0;
      iVar3 = CallDLL(iVar2,param_2,0,param_3);
      if (iVar3 == -1) {
        iVar2 = CallDLL(iVar2,param_2,uVar5,param_3);
      }
      else {
        iVar2 = 0;
      }
      if (iVar2 != 0) {
        FUN_004bcb92(iVar2);
        return -1;
      }
      pbVar1 = (byte *)((&DAT_006494a0)[(int)param_1 >> 5] + 4 + iVar4);
      *pbVar1 = *pbVar1 & 0xfd;
      return iVar3;
    }
  }
  DAT_00647bc0 = 0;
  DAT_00647bbc = 9;
  return -1;
}

