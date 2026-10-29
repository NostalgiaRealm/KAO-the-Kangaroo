/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001023 thunk_FUN_10006850
 * Signature and identifiers may be inferred. Body: 10001023-10001027
 * Decompiler message: 
 */

void thunk_FUN_10006850(void)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = &DAT_10031d50;
  do {
    if ((piVar1[-3] != 0) && (*piVar1 == 0)) {
      thunk_FUN_100065f0(piVar1[0x82],piVar1[0x83],iVar2);
    }
    piVar1 = piVar1 + 0x8d;
    iVar2 = iVar2 + 1;
  } while ((int)piVar1 < 0x100bed50);
  return;
}

