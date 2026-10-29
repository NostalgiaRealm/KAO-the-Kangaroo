/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000caae FUN_1000caae
 * Signature and identifiers may be inferred. Body: 1000caae-1000cad6
 * Decompiler message: 
 */

void FUN_1000caae(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_100df0a0;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  DAT_100deefc = 0;
  DAT_100def8c = 0;
  DAT_100df1a4 = 0;
  DAT_100def80 = 0;
  DAT_100def84 = 0;
  DAT_100def88 = 0;
  return;
}

