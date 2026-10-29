/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401320 thunk_FUN_00437a60
 * Signature and identifiers may be inferred. Body: 00401320-00401324
 * Decompiler message: 
 */

void thunk_FUN_00437a60(undefined4 param_1,uint param_2)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  uVar5 = 0;
  iVar3 = DAT_005261f4;
  if (param_2 != 0) {
    do {
      iVar4 = iVar3;
      if (DAT_005261f0 < iVar3 + 1U) {
        thunk_FUN_0042ec60(s_dw2__read_out_of_buffer__004d07d8);
        iVar4 = DAT_005261f4;
      }
      DAT_005261f4 = iVar4 + 1;
      bVar1 = *(byte *)(DAT_005261ec + iVar4);
      uVar2 = (uint)bVar1;
      switch(bVar1 >> 4) {
      case 0:
        thunk_FUN_00434c90(bVar1);
        break;
      case 1:
        thunk_FUN_004353d0(bVar1);
        break;
      case 2:
        thunk_FUN_00435a50(bVar1);
        break;
      case 3:
        thunk_FUN_00435d70(bVar1);
        break;
      case 4:
        thunk_FUN_00435ff0(bVar1);
        break;
      case 5:
        thunk_FUN_00436590(bVar1);
        break;
      case 6:
        thunk_FUN_00436760(bVar1);
        break;
      case 7:
        thunk_FUN_00436ea0(bVar1);
        break;
      case 8:
        thunk_FUN_00437120(bVar1);
        break;
      default:
        thunk_FUN_0042ec60(s_dw2__Invalid_Chunk___i__id__02X_004d08e8,uVar5,uVar2);
      }
      iVar4 = DAT_005261f4;
      uVar5 = uVar5 + 1;
      (&DAT_00525874)[uVar2] = (&DAT_00525874)[uVar2] + (DAT_005261f4 - iVar3);
      iVar3 = iVar4;
    } while (uVar5 < param_2);
  }
  return;
}

