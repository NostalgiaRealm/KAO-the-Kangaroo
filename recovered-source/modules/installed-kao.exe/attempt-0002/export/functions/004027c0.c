/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004027c0 thunk_FUN_0049a6b0
 * Signature and identifiers may be inferred. Body: 004027c0-004027c4
 * Decompiler message: 
 */

void thunk_FUN_0049a6b0(int param_1)

{
  undefined4 *puVar1;
  uint uVar2;
  
  if ((DAT_005cce40 != 0) && (param_1 != 0)) {
    thunk_FUN_0042ebd0(s_Max__i_kBytes_allocated__004dec88,
                       (int)(DAT_005ccf18 + (DAT_005ccf18 >> 0x1f & 0x3ffU)) >> 10);
    uVar2 = 0;
    if (DAT_005ccf38 != 0) {
      puVar1 = &DAT_005ccf28;
      do {
        thunk_FUN_0042ebd0(s__s__i___memory_allocated_at__08p_004dec54,puVar1[1],*puVar1,puVar1[-2],
                           puVar1[-1]);
        puVar1 = puVar1 + 4;
        uVar2 = uVar2 + 1;
      } while (uVar2 < DAT_005ccf38);
    }
  }
  return;
}

