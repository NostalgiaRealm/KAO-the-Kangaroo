/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040119f thunk_FUN_0049a450
 * Signature and identifiers may be inferred. Body: 0040119f-004011a3
 * Decompiler message: 
 */

undefined4 *
thunk_FUN_0049a450(undefined4 *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  size_t _Size;
  undefined4 *puVar3;
  uint uVar4;
  undefined4 *puVar5;
  
  _Size = 1;
  if (param_2 != 0) {
    _Size = param_2;
  }
  puVar3 = _malloc(_Size);
  if (puVar3 == (undefined4 *)0x0) {
    thunk_FUN_0042ec60(s__s__i___memory_allocation_error__004deb94,param_4,param_3,param_2);
  }
  if (DAT_005cce40 != 0) {
    if (DAT_005ccf38 != 0) {
      thunk_FUN_0042ec60(s_Too_many_allocations__increase_M_004deb5c);
    }
    iVar2 = DAT_005ccf38;
    iVar1 = DAT_005ccf38 * 4;
    DAT_005ccf38 = DAT_005ccf38 + 1;
    (&DAT_005ccf20)[iVar1] = puVar3;
    (&DAT_005ccf24)[iVar2 * 4] = param_2;
    (&DAT_005ccf28)[iVar2 * 4] = param_3;
    (&DAT_005ccf2c)[iVar2 * 4] = param_4;
    DAT_005cce44 = DAT_005cce44 + param_2;
    if (DAT_005ccf18 < DAT_005cce44) {
      DAT_005ccf18 = DAT_005cce44;
    }
  }
  puVar5 = puVar3;
  for (uVar4 = param_2 >> 2; uVar4 != 0; uVar4 = uVar4 - 1) {
    *puVar5 = *param_1;
    param_1 = param_1 + 1;
    puVar5 = puVar5 + 1;
  }
  for (param_2 = param_2 & 3; param_2 != 0; param_2 = param_2 - 1) {
    *(undefined1 *)puVar5 = *(undefined1 *)param_1;
    param_1 = (undefined4 *)((int)param_1 + 1);
    puVar5 = (undefined4 *)((int)puVar5 + 1);
  }
  return puVar3;
}

