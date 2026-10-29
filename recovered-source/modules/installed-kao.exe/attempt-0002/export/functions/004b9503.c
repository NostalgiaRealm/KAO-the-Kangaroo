/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b9503 FUN_004b9503
 * Signature and identifiers may be inferred. Body: 004b9503-004b958f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004b9503(undefined4 *param_1)

{
  undefined4 uVar1;
  int iVar2;
  void *pvVar3;
  
  iVar2 = FUN_004be011(param_1[4]);
  if (iVar2 == 0) {
    return 0;
  }
  if (param_1 == (undefined4 *)&DAT_004e0c20) {
    iVar2 = 0;
  }
  else {
    if (param_1 != (undefined4 *)&DAT_004e0c40) {
      return 0;
    }
    iVar2 = 1;
  }
  _DAT_00647c74 = _DAT_00647c74 + 1;
  if ((*(ushort *)(param_1 + 3) & 0x10c) != 0) {
    return 0;
  }
  if ((&DAT_00647c6c)[iVar2] == 0) {
    pvVar3 = _malloc(0x1000);
    (&DAT_00647c6c)[iVar2] = pvVar3;
    if (pvVar3 == (void *)0x0) {
      param_1[2] = param_1 + 5;
      *param_1 = param_1 + 5;
      param_1[6] = 2;
      param_1[1] = 2;
      goto LAB_004b957f;
    }
  }
  uVar1 = (&DAT_00647c6c)[iVar2];
  param_1[6] = 0x1000;
  param_1[2] = uVar1;
  *param_1 = uVar1;
  param_1[1] = 0x1000;
LAB_004b957f:
  *(ushort *)(param_1 + 3) = *(ushort *)(param_1 + 3) | 0x1102;
  return 1;
}

