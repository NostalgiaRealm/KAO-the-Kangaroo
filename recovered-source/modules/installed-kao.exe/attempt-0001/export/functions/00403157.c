/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403157 thunk_FUN_0049a380
 * Signature and identifiers may be inferred. Body: 00403157-0040315b
 * Decompiler message: 
 */

void * thunk_FUN_0049a380(size_t param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  size_t _Size;
  void *pvVar3;
  
  _Size = 1;
  if (param_1 != 0) {
    _Size = param_1;
  }
  pvVar3 = _malloc(_Size);
  if (pvVar3 == (void *)0x0) {
    thunk_FUN_0042ec60(s__s__i___memory_allocation_error__004deb94,param_3,param_2,param_1);
  }
  if (DAT_005cce40 != 0) {
    if (DAT_005ccf38 != 0) {
      thunk_FUN_0042ec60(s_Too_many_allocations__increase_M_004deb5c);
    }
    iVar2 = DAT_005ccf38;
    iVar1 = DAT_005ccf38 * 4;
    DAT_005ccf38 = DAT_005ccf38 + 1;
    (&DAT_005ccf20)[iVar1] = pvVar3;
    (&DAT_005ccf24)[iVar2 * 4] = param_1;
    (&DAT_005ccf28)[iVar2 * 4] = param_2;
    (&DAT_005ccf2c)[iVar2 * 4] = param_3;
    DAT_005cce44 = DAT_005cce44 + param_1;
    if (DAT_005ccf18 < DAT_005cce44) {
      DAT_005ccf18 = DAT_005cce44;
    }
  }
  return pvVar3;
}

