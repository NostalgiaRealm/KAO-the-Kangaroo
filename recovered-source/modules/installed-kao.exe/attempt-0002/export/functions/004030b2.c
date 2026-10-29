/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004030b2 thunk_FUN_0049a8d0
 * Signature and identifiers may be inferred. Body: 004030b2-004030b6
 * Decompiler message: 
 */

void * thunk_FUN_0049a8d0(size_t param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  size_t _Size;
  void *pvVar2;
  int iVar3;
  
  _Size = 1;
  if (param_1 != 0) {
    _Size = param_1;
  }
  pvVar2 = _malloc(_Size);
  if (pvVar2 == (void *)0x0) {
    thunk_FUN_0042ec60(s__s__i___memory_allocation_error__004deb94,param_4,param_3,param_1);
  }
  if (DAT_005cce40 != 0) {
    if (DAT_005ccf38 != 0) {
      thunk_FUN_0042ec60(s_Too_many_allocations__increase_M_004deb5c);
    }
    iVar1 = DAT_005ccf38;
    iVar3 = DAT_005ccf38 * 4;
    DAT_005ccf38 = DAT_005ccf38 + 1;
    (&DAT_005ccf20)[iVar3] = pvVar2;
    (&DAT_005ccf24)[iVar1 * 4] = param_1;
    (&DAT_005ccf28)[iVar1 * 4] = param_3;
    (&DAT_005ccf2c)[iVar1 * 4] = param_4;
    DAT_005cce44 = DAT_005cce44 + param_1;
    if (DAT_005ccf18 < DAT_005cce44) {
      DAT_005ccf18 = DAT_005cce44;
    }
  }
  if (DAT_005cce4c == 0) {
    if (param_1 == 0) {
      return pvVar2;
    }
    iVar3 = FUN_004b53bc(pvVar2,param_1,1,param_2);
  }
  else {
    if (param_1 == 0) {
      return pvVar2;
    }
    iVar3 = FUN_004b53bc(pvVar2,param_1,1,param_2);
  }
  if (iVar3 == 0) {
    thunk_FUN_0042ec60(s__s__i___File_reading_failure__si_004deca8,param_4,param_3,param_1);
  }
  return pvVar2;
}

