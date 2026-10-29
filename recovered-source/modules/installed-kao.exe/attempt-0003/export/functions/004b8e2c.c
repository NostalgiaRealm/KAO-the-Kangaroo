/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b8e2c FUN_004b8e2c
 * Signature and identifiers may be inferred. Body: 004b8e2c-004b8fd8
 * Decompiler message: 
 */

int FUN_004b8e2c(uint param_1,char *param_2,uint param_3)

{
  int *piVar1;
  char *pcVar2;
  byte bVar3;
  char cVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  char local_418 [1028];
  int local_14;
  int local_10;
  int local_c;
  char *local_8;
  
  if (param_1 < DAT_006495dc) {
    piVar1 = &DAT_006494a0 + ((int)param_1 >> 5);
    iVar7 = (param_1 & 0x1f) * 8;
    bVar3 = *(byte *)(*piVar1 + 4 + iVar7);
    if ((bVar3 & 1) != 0) {
      local_c = 0;
      local_14 = 0;
      if (param_3 == 0) {
        return 0;
      }
      if ((bVar3 & 0x20) != 0) {
        FUN_004b9a00(param_1,0,2);
      }
      if ((*(byte *)((undefined4 *)(*piVar1 + iVar7) + 1) & 0x80) == 0) {
        iVar6 = CallDLL(*(undefined4 *)(*piVar1 + iVar7),param_2,param_3,&local_10,0);
        if (iVar6 == 0) {
          param_1 = CallDLL();
        }
        else {
          local_c = local_10;
          param_1 = 0;
        }
LAB_004b8f25:
        if (local_c != 0) {
          return local_c - local_14;
        }
        if (param_1 != 0) {
          if (param_1 == 5) {
            DAT_00647bbc = 9;
            DAT_00647bc0 = 5;
            return -1;
          }
          FUN_004bcb92(param_1);
          return -1;
        }
      }
      else {
        local_8 = param_2;
        param_1 = 0;
        if (param_3 != 0) {
          do {
            pcVar5 = local_418;
            do {
              if (param_3 <= (uint)((int)local_8 - (int)param_2)) break;
              pcVar2 = local_8 + 1;
              cVar4 = *local_8;
              local_8 = pcVar2;
              if (cVar4 == '\n') {
                local_14 = local_14 + 1;
                *pcVar5 = '\r';
                pcVar5 = pcVar5 + 1;
              }
              *pcVar5 = cVar4;
              pcVar5 = pcVar5 + 1;
            } while ((int)pcVar5 - (int)local_418 < 0x400);
            iVar6 = CallDLL(*(undefined4 *)(*piVar1 + iVar7),local_418,(int)pcVar5 - (int)local_418,
                            &local_10,0);
            if (iVar6 == 0) {
              param_1 = CallDLL();
              goto LAB_004b8f25;
            }
            local_c = local_c + local_10;
            if ((local_10 < (int)pcVar5 - (int)local_418) ||
               (param_3 <= (uint)((int)local_8 - (int)param_2))) goto LAB_004b8f25;
          } while( true );
        }
      }
      if (((*(byte *)(*piVar1 + 4 + iVar7) & 0x40) != 0) && (*param_2 == '\x1a')) {
        return 0;
      }
      DAT_00647bbc = 0x1c;
      DAT_00647bc0 = 0;
      return -1;
    }
  }
  DAT_00647bc0 = 0;
  DAT_00647bbc = 9;
  return -1;
}

