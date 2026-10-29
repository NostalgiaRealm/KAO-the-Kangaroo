/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000a641 FUN_1000a641
 * Signature and identifiers may be inferred. Body: 1000a641-1000a7b6
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000a641(int param_1,short param_2)

{
  int iVar1;
  int iVar2;
  ushort uVar3;
  undefined4 uVar4;
  undefined2 extraout_var;
  SIZE_T SVar5;
  LPVOID pvVar6;
  int iVar7;
  
  if (*(short *)(&DAT_1001658d + param_1 * 0x24) == param_2) {
    uVar4 = 0;
  }
  else {
    uVar3 = FUN_1000a540(param_1);
    if (CONCAT22(extraout_var,uVar3) < 0x10000) {
      SVar5 = DAT_10016575 + 100;
      pvVar6 = FUN_1000a442(SVar5);
      if (pvVar6 == (LPVOID)0x0) {
        uVar4 = 1;
      }
      else {
        iVar1 = *(int *)(&DAT_10016585 + param_1 * 0x24);
        iVar2 = *(int *)(&DAT_10016589 + param_1 * 0x24);
        iVar7 = FUN_1000a16f((int)pvVar6,iVar1,iVar2,DAT_10016569,DAT_10016565,DAT_1001657d,
                             DAT_10016575);
        if (param_2 == 1) {
          FUN_10009da9(DAT_10016579 + iVar1,(iVar2 - iVar1) + 1,(int)pvVar6,iVar7,uVar3);
          *(undefined2 *)(&DAT_1001658d + param_1 * 0x24) = 1;
        }
        else {
          FUN_10009d4a(DAT_10016579 + iVar1,(iVar2 - iVar1) + 1,(int)pvVar6,iVar7,uVar3);
          *(undefined2 *)(&DAT_1001658d + param_1 * 0x24) = 0;
        }
        FUN_1000a47f(pvVar6,SVar5);
        uVar4 = 0;
      }
    }
    else {
      uVar4 = 1;
    }
  }
  return uVar4;
}

