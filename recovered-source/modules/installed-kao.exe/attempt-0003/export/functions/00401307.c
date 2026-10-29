/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401307 thunk_FUN_00493e20
 * Signature and identifiers may be inferred. Body: 00401307-0040130b
 * Decompiler message: 
 */

void thunk_FUN_00493e20(void)

{
  int iVar1;
  int *piVar2;
  
  (*DAT_005ccda8)(2,8);
  (*DAT_005ccda8)(1,0);
  (*DAT_005ccda8)(5,0);
  (*DAT_005ccda8)(4,1);
  piVar2 = &DAT_005b4538;
  iVar1 = 0x24e;
  do {
    if (-1 < *piVar2) {
      thunk_FUN_004938b0(iVar1,0x1ae,0x28,0x28,0xffffffff,(&DAT_005b451c)[*piVar2 * 2],0,0,
                         0x3f800000,0x3f800000);
    }
    iVar1 = iVar1 + -0x2b;
    piVar2 = piVar2 + 1;
  } while (0x1a2 < iVar1);
  return;
}

