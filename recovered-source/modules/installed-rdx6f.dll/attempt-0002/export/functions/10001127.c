/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001127 thunk_FUN_10002ac0
 * Signature and identifiers may be inferred. Body: 10001127-1000112b
 * Decompiler message: 
 */

undefined4 thunk_FUN_10002ac0(undefined4 *param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = DAT_10025cb8;
  if (DAT_10025cb8 < 3) {
    if (param_1 == (undefined4 *)0x0) {
      iVar2 = DAT_10025cb8 * 0x2fc4;
      (&DAT_10025e20)[DAT_10025cb8 * 0xbf1] = 0;
      (&DAT_10025e24)[uVar1 * 0xbf1] = 0;
      *(undefined4 *)(&DAT_10025e28 + iVar2) = 0;
      *(undefined4 *)(&DAT_10025e2c + iVar2) = 0;
    }
    else {
      iVar2 = DAT_10025cb8 * 0x2fc4;
      (&DAT_10025e20)[DAT_10025cb8 * 0xbf1] = *param_1;
      (&DAT_10025e24)[uVar1 * 0xbf1] = param_1[1];
      *(undefined4 *)(&DAT_10025e28 + iVar2) = param_1[2];
      *(undefined4 *)(&DAT_10025e2c + iVar2) = param_1[3];
    }
    wsprintfA(&DAT_10025e40 + uVar1 * 0x2fc4,&DAT_1001cd9c,param_2);
    iVar2 = DAT_10025cb8 * 0xbf1;
    DAT_10025cb8 = DAT_10025cb8 + 1;
    (&DAT_10028dcc)[iVar2] = 0;
  }
  return 1;
}

