/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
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
  if (DAT_100de120 == (code *)0x0) {
    DAT_100de120 = thunk_FUN_10004990;
  }
  if (DAT_100de124 == (code *)0x0) {
    DAT_100de124 = thunk_FUN_100049b0;
  }
  if (DAT_100de128 == (code *)0x0) {
    DAT_100de128 = thunk_FUN_100049d0;
  }
  if (DAT_100de12c == (code *)0x0) {
    DAT_100de12c = thunk_FUN_100049f0;
  }
  if (DAT_100de118 != 0x18) {
    (*DAT_100de124)(s_Invalid_structure_size__rimport__1001e414);
  }
  return &DAT_1001e2b0;
}

