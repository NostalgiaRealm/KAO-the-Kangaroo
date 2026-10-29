/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010dc thunk_FUN_10004dc0
 * Signature and identifiers may be inferred. Body: 100010dc-100010e0
 * Decompiler message: 
 */

void thunk_FUN_10004dc0(void)

{
  int iVar1;
  int **ppiVar2;
  int *piStack_44;
  int *apiStack_40 [4];
  
  apiStack_40[3] = (int *)0x0;
  apiStack_40[2] = (int *)&DAT_100bed4c;
  apiStack_40[1] = DAT_100bed38;
  apiStack_40[0] = (int *)0x10004dd6;
  (**(code **)(*DAT_100bed38 + 0x18))();
  apiStack_40[0] = DAT_100bed4c;
  piStack_44 = DAT_100bed48;
  ppiVar2 = &piStack_44;
  (**(code **)(*DAT_100bed48 + 0x14))();
  for (iVar1 = 0xb; ppiVar2 = ppiVar2 + 1, iVar1 != 0; iVar1 = iVar1 + -1) {
    *ppiVar2 = (int *)0x0;
  }
  apiStack_40[1] = (int *)0x0;
  apiStack_40[2] = (int *)0x0;
  apiStack_40[3] = (int *)DAT_10025cc0;
  apiStack_40[0] = (int *)0x2c;
  (**(code **)(*DAT_100bed4c + 0x44))(DAT_100bed4c,apiStack_40);
  (**(code **)(*DAT_100bed48 + 0x30))(DAT_100bed48,DAT_100bed4c);
  return;
}

