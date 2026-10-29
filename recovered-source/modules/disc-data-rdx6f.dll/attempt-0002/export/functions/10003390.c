/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10003390 FUN_10003390
 * Signature and identifiers may be inferred. Body: 10003390-100033c7
 * Decompiler message: 
 */

int __cdecl FUN_10003390(int param_1)

{
  uint uVar1;
  
  uVar1 = *(uint *)(&DAT_10025ec8 + param_1 * 0x2fc4);
  if ((uVar1 & 1) != 0) {
    return 0x10;
  }
  if ((uVar1 & 2) != 0) {
    return 0x18;
  }
  return (uVar1 & 4) << 3;
}

