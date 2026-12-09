/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402306 thunk_FUN_00474110
 * Signature and identifiers may be inferred. Body: 00402306-0040230a
 * Decompiler message: 
 */

void __thiscall thunk_FUN_00474110(int param_1,int param_2,byte *param_3)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  byte *pbVar5;
  int iVar6;
  bool bVar7;
  int iStack_8;
  int iStack_4;
  
  iStack_4 = 0;
  if (0 < *(int *)(param_1 + 4)) {
    iStack_8 = 0;
    do {
      iVar6 = *(int *)(param_1 + 8) + iStack_8;
      if (param_3 == (byte *)0x0) {
LAB_00474186:
        iVar2 = 0;
        if (0 < *(int *)(iVar6 + 4)) {
          iVar4 = 0;
          do {
            pbVar3 = *(byte **)(*(int *)(iVar6 + 8) + 4 + iVar4);
            bVar1 = *pbVar3;
            while (bVar1 != 0) {
              pbVar3 = pbVar3 + 1;
              *(undefined1 *)((uint)bVar1 + param_2) = 1;
              bVar1 = *pbVar3;
            }
            iVar2 = iVar2 + 1;
            iVar4 = iVar4 + 0xc;
          } while (iVar2 < *(int *)(iVar6 + 4));
        }
      }
      else {
        pbVar3 = *(byte **)(iVar6 + 0xc);
        pbVar5 = param_3;
        if (*(int *)(param_1 + 0x10) == 0) {
          do {
            bVar1 = *pbVar3;
            bVar7 = bVar1 < *pbVar5;
            if (bVar1 != *pbVar5) {
LAB_0047417d:
              iVar2 = (1 - (uint)bVar7) - (uint)(bVar7 != 0);
              goto LAB_00474182;
            }
            if (bVar1 == 0) break;
            bVar1 = pbVar3[1];
            bVar7 = bVar1 < pbVar5[1];
            if (bVar1 != pbVar5[1]) goto LAB_0047417d;
            pbVar3 = pbVar3 + 2;
            pbVar5 = pbVar5 + 2;
          } while (bVar1 != 0);
          iVar2 = 0;
        }
        else {
          iVar2 = __strcmpi((char *)pbVar3,(char *)param_3);
        }
LAB_00474182:
        if (iVar2 == 0) goto LAB_00474186;
      }
      iStack_4 = iStack_4 + 1;
      iStack_8 = iStack_8 + 0x10;
    } while (iStack_4 < *(int *)(param_1 + 4));
  }
  return;
}

