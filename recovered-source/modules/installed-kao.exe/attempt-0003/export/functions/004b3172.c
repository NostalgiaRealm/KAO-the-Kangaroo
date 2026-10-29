/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b3172 FUN_004b3172
 * Signature and identifiers may be inferred. Body: 004b3172-004b31fc
 * Decompiler message: 
 */

int FUN_004b3172(byte *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  
  while( true ) {
    if (DAT_004e0afc < 2) {
      uVar1 = (byte)PTR_DAT_004e08f0[(uint)*param_1 * 2] & 8;
    }
    else {
      uVar1 = FUN_004b6f3b(*param_1,8);
    }
    if (uVar1 == 0) break;
    param_1 = param_1 + 1;
  }
  uVar1 = (uint)*param_1;
  pbVar5 = param_1 + 1;
  if ((uVar1 == 0x2d) || (uVar4 = uVar1, uVar1 == 0x2b)) {
    uVar4 = (uint)*pbVar5;
    pbVar5 = param_1 + 2;
  }
  iVar3 = 0;
  while( true ) {
    if (DAT_004e0afc < 2) {
      uVar2 = (byte)PTR_DAT_004e08f0[uVar4 * 2] & 4;
    }
    else {
      uVar2 = FUN_004b6f3b(uVar4,4);
    }
    if (uVar2 == 0) break;
    iVar3 = (uVar4 - 0x30) + iVar3 * 10;
    uVar4 = (uint)*pbVar5;
    pbVar5 = pbVar5 + 1;
  }
  if (uVar1 == 0x2d) {
    iVar3 = -iVar3;
  }
  return iVar3;
}

