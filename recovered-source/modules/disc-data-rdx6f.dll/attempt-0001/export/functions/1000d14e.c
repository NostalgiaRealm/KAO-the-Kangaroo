/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000d14e FUN_1000d14e
 * Signature and identifiers may be inferred. Body: 1000d14e-1000d2cf
 * Decompiler message: 
 */

int __cdecl FUN_1000d14e(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  DWORD *pDVar5;
  undefined4 *puVar6;
  uint uVar7;
  BOOL BVar8;
  DWORD DVar9;
  
  if ((param_2 != 4) && (param_2 != 3)) {
    if ((param_1 == 2) || (((param_1 == 0x15 || (param_1 == 0x16)) || (param_1 == 0xf)))) {
      FUN_10009f7d(1);
      if (((param_1 == 2) || (param_1 == 0x15)) && (DAT_100ded4c == 0)) {
        BVar8 = SetConsoleCtrlHandler((PHANDLER_ROUTINE)&LAB_1000d2d0,1);
        if (BVar8 != 1) {
          DVar9 = GetLastError();
          pDVar5 = FUN_1000e8d1();
          *pDVar5 = DVar9;
          FUN_10009fde(1);
          goto LAB_1000d284;
        }
        DAT_100ded4c = 1;
      }
      iVar4 = DAT_100ded48;
      iVar3 = DAT_100ded44;
      iVar2 = DAT_100ded40;
      iVar1 = DAT_100ded3c;
      if (param_1 == 2) {
        DAT_100ded3c = param_2;
        param_2 = iVar1;
      }
      else if (param_1 == 0xf) {
        DAT_100ded48 = param_2;
        param_2 = iVar4;
      }
      else if (param_1 == 0x15) {
        DAT_100ded40 = param_2;
        param_2 = iVar2;
      }
      else if (param_1 == 0x16) {
        DAT_100ded44 = param_2;
        param_2 = iVar3;
      }
      FUN_10009fde(1);
      return param_2;
    }
    if (((param_1 == 8) || (param_1 == 4)) || (param_1 == 0xb)) {
      pDVar5 = FUN_1000a39f();
      if ((undefined *)pDVar5[0x14] == &DAT_10020f60) {
        puVar6 = _malloc(DAT_10020fe0);
        pDVar5[0x14] = (DWORD)puVar6;
        if (puVar6 == (undefined4 *)0x0) goto LAB_1000d284;
        FUN_1000cc90(puVar6,(undefined4 *)&DAT_10020f60,DAT_10020fe0);
      }
      uVar7 = FUN_1000d4b4(param_1,pDVar5[0x14]);
      if (uVar7 != 0) {
        iVar1 = *(int *)(uVar7 + 8);
        do {
          if (*(int *)(uVar7 + 4) != param_1) {
            return iVar1;
          }
          *(int *)(uVar7 + 8) = param_2;
          uVar7 = uVar7 + 0xc;
        } while (uVar7 < pDVar5[0x14] + DAT_10020fe4 * 0xc);
        return iVar1;
      }
    }
  }
LAB_1000d284:
  pDVar5 = FUN_1000e8c8();
  *pDVar5 = 0x16;
  return -1;
}

