/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b4710 FUN_004b4710
 * Signature and identifiers may be inferred. Body: 004b4710-004b475c
 * Decompiler message: 
 */

float10 FUN_004b4710(byte *param_1)

{
  uint uVar1;
  size_t sVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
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
  uVar5 = 0;
  uVar4 = 0;
  sVar2 = _strlen((char *)param_1);
  iVar3 = FUN_004b9d21(param_1,sVar2,uVar4,uVar5);
  return (float10)*(double *)(iVar3 + 0x10);
}

