/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001028 thunk_FUN_10002bb0
 * Signature and identifiers may be inferred. Body: 10001028-1000102c
 * Decompiler message: 
 */

void thunk_FUN_10002bb0(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  DAT_10025cb8 = 0;
  DirectDrawEnumerateA(thunk_FUN_10002ac0,0);
  if (DAT_100de0c0 != 0) {
    iVar1 = DAT_10025cb8 * 0x2fc4;
    puVar3 = &DAT_10025e20;
    puVar4 = &DAT_10025e20 + DAT_10025cb8 * 0xbf1;
    for (iVar2 = 0xbf1; iVar2 != 0; iVar2 = iVar2 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + 1;
      puVar4 = puVar4 + 1;
    }
    wsprintfA(&DAT_10025e40 + iVar1,s__s_DX_Software_1001cda0,&DAT_10025e40 + iVar1);
    iVar1 = DAT_10025cb8 * 0xbf1;
    DAT_10025cb8 = DAT_10025cb8 + 1;
    (&DAT_10028dcc)[iVar1] = 1;
  }
  return;
}

