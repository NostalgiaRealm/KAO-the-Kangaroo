/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0045f150 reviewed_ilt_target_0045f150
 * Signature and identifiers may be inferred. Body: 0045f150-0045f2b8
 * Decompiler message: 
 */

undefined4 reviewed_ilt_target_0045f150(float *param_1,float param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = DAT_00635744;
  iVar4 = DAT_00635740;
  while( true ) {
    if (iVar4 == 0) {
      iVar3 = DAT_00635748 + DAT_00635738;
      iVar4 = DAT_0063573c;
      while( true ) {
        iVar1 = DAT_00635750;
        iVar2 = DAT_00635754;
        if (iVar3 == 0) {
          while( true ) {
            if (iVar1 == 0) {
              return 1;
            }
            if ((((iVar2 != DAT_00578de0) && (*(float *)(iVar2 + 8) < param_1[1])) &&
                ((*(float *)(iVar2 + 4) <= param_2 + *param_1 &&
                 ((*(float *)(iVar2 + 0xc) <= param_2 + param_1[2] &&
                  (*param_1 - param_2 <= *(float *)(iVar2 + 0x10))))))) &&
               (param_1[2] - param_2 <= *(float *)(iVar2 + 0x18))) break;
            iVar1 = iVar1 + -1;
            iVar2 = iVar2 + 0x200;
          }
          return 0;
        }
        if (((iVar4 != DAT_00578de0) && (*(float *)(iVar4 + 8) < param_1[1])) &&
           ((*(float *)(iVar4 + 4) <= param_2 + *param_1 &&
            (((*(float *)(iVar4 + 0xc) <= param_2 + param_1[2] &&
              (*param_1 - param_2 <= *(float *)(iVar4 + 0x10))) &&
             (param_1[2] - param_2 <= *(float *)(iVar4 + 0x18))))))) break;
        iVar4 = iVar4 + 0x200;
        iVar3 = iVar3 + -1;
      }
      return 0;
    }
    if (((((iVar3 != DAT_00578de0) && (*(float *)(iVar3 + 8) < param_1[1])) &&
         (*(float *)(iVar3 + 4) <= param_2 + *param_1)) &&
        ((*(float *)(iVar3 + 0xc) <= param_2 + param_1[2] &&
         (*param_1 - param_2 <= *(float *)(iVar3 + 0x10))))) &&
       (param_1[2] - param_2 <= *(float *)(iVar3 + 0x18))) break;
    iVar3 = iVar3 + 0x200;
    iVar4 = iVar4 + -1;
  }
  return 0;
}

