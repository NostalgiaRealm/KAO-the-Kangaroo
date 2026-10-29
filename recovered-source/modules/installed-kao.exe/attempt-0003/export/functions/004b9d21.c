/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b9d21 FUN_004b9d21
 * Signature and identifiers may be inferred. Body: 004b9d21-004b9db1
 * Decompiler message: 
 */

undefined * FUN_004b9d21(int param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  undefined1 local_1c [12];
  undefined4 local_10;
  undefined4 uStack_c;
  int local_8;
  
  uVar3 = 0;
  uVar1 = FUN_004bf232(local_1c,&local_8,param_1,0,0,0,0);
  if ((uVar1 & 4) == 0) {
    iVar2 = FUN_004bd91c(local_1c,&local_10);
    if (((uVar1 & 2) != 0) || (iVar2 == 1)) {
      uVar3 = 0x80;
    }
    if (((uVar1 & 1) != 0) || (iVar2 == 2)) {
      uVar3 = uVar3 | 0x100;
    }
  }
  else {
    uVar3 = 0x200;
    local_10 = 0;
    uStack_c = 0;
  }
  *(uint *)PTR_DAT_004e0e80 = uVar3;
  *(int *)(PTR_DAT_004e0e80 + 4) = local_8 - param_1;
  *(ulonglong *)(PTR_DAT_004e0e80 + 0x10) = CONCAT44(uStack_c,local_10);
  return PTR_DAT_004e0e80;
}

