/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004016a9 thunk_FUN_0046cf70
 * Signature and identifiers may be inferred. Body: 004016a9-004016ad
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0046cf70(int param_1)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 auStack_1c [7];
  
  if ((((DAT_00578d80 != 0) && (DAT_0055b07c != 0)) && (DAT_00578de0 == 0)) &&
     (iVar1 = thunk_FUN_00426280(), iVar1 != 0)) {
    uStack_28 = DAT_0056602c;
    uStack_24 = DAT_00566030;
    uStack_20 = DAT_00566034;
    if (param_1 == 0) {
      puVar2 = &DAT_00566088;
    }
    else {
      iVar1 = thunk_FUN_00444d60(&uStack_28,auStack_1c,1,0x41200000);
      if (iVar1 == 0) {
        return;
      }
      puVar2 = auStack_1c;
    }
    thunk_FUN_004175a0(&DAT_005660d0,&uStack_28,puVar2,DAT_005660e0,1,_DAT_00566010 * 24.0);
  }
  return;
}

