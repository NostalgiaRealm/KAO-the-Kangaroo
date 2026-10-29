/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10001023 thunk_FUN_100067e0
 * Signature and identifiers may be inferred. Body: 10001023-10001027
 * Decompiler message: 
 */

void thunk_FUN_100067e0(void)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = &DAT_10031d50;
  do {
    if ((piVar1[-3] != 0) && (*piVar1 == 0)) {
      thunk_FUN_10006580(piVar1[0x82],piVar1[0x83],iVar2);
    }
    piVar1 = piVar1 + 0x8d;
    iVar2 = iVar2 + 1;
  } while ((int)piVar1 < 0x100bed50);
  return;
}

