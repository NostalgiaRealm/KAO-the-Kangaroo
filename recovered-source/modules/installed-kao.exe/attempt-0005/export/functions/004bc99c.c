/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bc99c FUN_004bc99c
 * Signature and identifiers may be inferred. Body: 004bc99c-004bcb91
 * Decompiler message: 
 */

int FUN_004bc99c(uint param_1,char *param_2,char *param_3)

{
  int *piVar1;
  byte *pbVar2;
  char cVar3;
  byte bVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  char *pcVar8;
  undefined4 uVar9;
  int iVar10;
  int *piVar11;
  undefined4 uVar12;
  int local_10;
  char *local_c;
  char local_5;
  
  if (param_1 < DAT_006495dc) {
    iVar7 = (param_1 & 0x1f) * 8;
    piVar1 = &DAT_006494a0 + ((int)param_1 >> 5);
    bVar4 = *(byte *)((&DAT_006494a0)[(int)param_1 >> 5] + iVar7 + 4);
    if ((bVar4 & 1) != 0) {
      local_c = (char *)0x0;
      if ((param_3 == (char *)0x0) || ((bVar4 & 2) != 0)) {
        return 0;
      }
      pcVar6 = param_2;
      if (((bVar4 & 0x48) != 0) &&
         (cVar3 = *(char *)((&DAT_006494a0)[(int)param_1 >> 5] + iVar7 + 5), cVar3 != '\n')) {
        param_3 = (char *)((int)param_3 + -1);
        *param_2 = cVar3;
        pcVar6 = param_2 + 1;
        local_c = (char *)0x1;
        *(undefined1 *)(*piVar1 + 5 + iVar7) = 10;
      }
      piVar11 = &local_10;
      uVar12 = 0;
      uVar9 = *(undefined4 *)(*piVar1 + iVar7);
      iVar10 = (int)param_3;
      iVar5 = CallDLL(uVar9,pcVar6,param_3,piVar11,0);
      if (iVar5 == 0) {
        iVar7 = CallDLL(uVar9,pcVar6,iVar10,piVar11,uVar12);
        if (iVar7 == 5) {
          DAT_00647bbc = 9;
          DAT_00647bc0 = 5;
          return -1;
        }
        if (iVar7 != 0x6d) {
          FUN_004bcb92(iVar7);
          return -1;
        }
        return 0;
      }
      bVar4 = *(byte *)(*piVar1 + 4 + iVar7);
      if ((bVar4 & 0x80) == 0) {
        return (int)local_c + local_10;
      }
      if ((local_10 == 0) || (*param_2 != '\n')) {
        bVar4 = bVar4 & 0xfb;
      }
      else {
        bVar4 = bVar4 | 4;
      }
      *(byte *)(*piVar1 + 4 + iVar7) = bVar4;
      param_3 = param_2;
      local_c = param_2 + (int)local_c + local_10;
      pcVar8 = param_2;
      if (param_2 < local_c) {
        do {
          cVar3 = *param_3;
          if (cVar3 == '\x1a') {
            pbVar2 = (byte *)(*piVar1 + 4 + iVar7);
            bVar4 = *pbVar2;
            if ((bVar4 & 0x40) == 0) {
              *pbVar2 = bVar4 | 2;
            }
            break;
          }
          if (cVar3 == '\r') {
            if (param_3 < local_c + -1) {
              if (param_3[1] == '\n') {
                param_3 = param_3 + 2;
                goto LAB_004bcb32;
              }
              *pcVar8 = '\r';
              pcVar8 = pcVar8 + 1;
              param_3 = param_3 + 1;
            }
            else {
              param_3 = param_3 + 1;
              iVar5 = CallDLL(*(undefined4 *)(*piVar1 + iVar7),&local_5,1,&local_10,0);
              if (((iVar5 == 0) && (iVar5 = CallDLL(uVar9,pcVar6,iVar10,piVar11,uVar12), iVar5 != 0)
                  ) || (local_10 == 0)) {
LAB_004bcb4c:
                *pcVar8 = '\r';
LAB_004bcb4f:
                pcVar8 = pcVar8 + 1;
              }
              else if ((*(byte *)(*piVar1 + 4 + iVar7) & 0x48) == 0) {
                if ((pcVar8 == param_2) && (local_5 == '\n')) {
LAB_004bcb32:
                  *pcVar8 = '\n';
                  goto LAB_004bcb4f;
                }
                FUN_004b9a00(param_1,0xffffffff,1);
                if (local_5 != '\n') goto LAB_004bcb4c;
              }
              else {
                if (local_5 == '\n') goto LAB_004bcb32;
                *pcVar8 = '\r';
                pcVar8 = pcVar8 + 1;
                *(char *)(*piVar1 + 5 + iVar7) = local_5;
              }
            }
          }
          else {
            *pcVar8 = cVar3;
            pcVar8 = pcVar8 + 1;
            param_3 = param_3 + 1;
          }
        } while (param_3 < local_c);
      }
      return (int)pcVar8 - (int)param_2;
    }
  }
  DAT_00647bc0 = 0;
  DAT_00647bbc = 9;
  return -1;
}

