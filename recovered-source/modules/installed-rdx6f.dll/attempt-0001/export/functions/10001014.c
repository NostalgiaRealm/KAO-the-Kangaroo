/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001014 _QueryInterface@4
 * Signature and identifiers may be inferred. Body: 10001014-10001018
 * Decompiler message: 
 */

undefined * _QueryInterface_4(undefined4 *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  
                    /* 0x1014  1  _QueryInterface@4 */
  DAT_100de130 = param_1;
  if (param_1 == (undefined4 *)0x0) {
    return (undefined *)0x0;
  }
  puVar2 = &DAT_100de118;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_1;
    param_1 = param_1 + 1;
    puVar2 = puVar2 + 1;
  }
  DAT_100de130 = &DAT_100de118;
  if (DAT_100de120 == (undefined1 *)0x0) {
    DAT_100de120 = &LAB_1000105a;
  }
  if (DAT_100de124 == (code *)0x0) {
    DAT_100de124 = thunk_FUN_100049b0;
  }
  if (DAT_100de128 == (undefined1 *)0x0) {
    DAT_100de128 = &LAB_10001181;
  }
  if (DAT_100de12c == (undefined1 *)0x0) {
    DAT_100de12c = &LAB_10001064;
  }
  if (DAT_100de118 != 0x18) {
    (*DAT_100de124)(s_Invalid_structure_size__rimport__1001e414);
  }
  return &DAT_1001e2b0;
}

