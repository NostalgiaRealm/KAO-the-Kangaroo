/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040144c thunk_FUN_004065d0
 * Signature and identifiers may be inferred. Body: 0040144c-00401450
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004065d0(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 ****ppppuVar4;
  undefined4 ***apppuStack_64 [9];
  undefined *puStack_40;
  undefined4 *puStack_3c;
  undefined4 auStack_2c [6];
  undefined4 uStack_14;
  undefined2 uStack_a;
  undefined4 uStack_4;
  
  if (DAT_005ccf78 != 0) {
    uStack_14 = 0xac44;
    uStack_a = 0x10;
    uStack_4 = 80000;
    puVar3 = auStack_2c;
    ppppuVar4 = apppuStack_64;
    for (iVar2 = 0xb; iVar2 != 0; iVar2 = iVar2 + -1) {
      *ppppuVar4 = (undefined4 ***)*puVar3;
      puVar3 = puVar3 + 1;
      ppppuVar4 = ppppuVar4 + 1;
    }
    thunk_FUN_0049ca50(&DAT_0050bdc8);
    puVar3 = auStack_2c;
    ppppuVar4 = apppuStack_64;
    for (iVar2 = 0xb; iVar2 != 0; iVar2 = iVar2 + -1) {
      *ppppuVar4 = (undefined4 ***)*puVar3;
      puVar3 = puVar3 + 1;
      ppppuVar4 = ppppuVar4 + 1;
    }
    thunk_FUN_0049ca50(&DAT_004e4c94);
    puStack_3c = &DAT_004e4890;
    puStack_40 = &DAT_004c9178;
    apppuStack_64[8] = (undefined4 ***)DAT_0050bdc8;
    apppuStack_64[7] = (undefined4 ***)0x406644;
    (**(code **)*DAT_0050bdc8)();
    apppuStack_64[7] = (undefined4 ***)0x0;
    apppuStack_64[6] = (undefined4 ***)0x0;
    apppuStack_64[5] = (undefined4 ***)0x0;
    apppuStack_64[4] = (undefined4 ***)0x0;
    apppuStack_64[3] = (undefined4 ***)0x406652;
    _DAT_004e487c = CallDLL();
    apppuStack_64[3] = apppuStack_64 + 6;
    apppuStack_64[2] = (undefined4 ***)0x0;
    apppuStack_64[1] = (undefined4 ***)0x0;
    apppuStack_64[0] = (undefined4 ***)&LAB_00401d2a;
    _DAT_004e4878 = 20000;
    _DAT_004e4880 = 60000;
    _DAT_004e4884 = _DAT_004e487c;
    DAT_004e4888 = _DAT_004e487c;
    uVar1 = CallDLL(0,0);
    CallDLL(uVar1,1);
    (**(code **)(*DAT_004e4890 + 0xc))(DAT_004e4890,2,&DAT_004e4878);
  }
  return;
}

