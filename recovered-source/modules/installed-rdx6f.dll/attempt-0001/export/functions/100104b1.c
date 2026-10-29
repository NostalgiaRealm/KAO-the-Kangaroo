/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100104b1 FUN_100104b1
 * Signature and identifiers may be inferred. Body: 100104b1-10010596
 * Decompiler message: 
 */

int FUN_100104b1(uint param_1,LCTYPE param_2,char *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  char *_Source;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = 0x1a;
  do {
    iVar1 = (iVar2 + iVar3) / 2;
    if (param_1 == *(uint *)(&DAT_100213a0 + iVar1 * 0x2c)) {
      if (param_2 == 1) {
        _Source = &DAT_100213a4 + iVar1 * 0x2c;
      }
      else if (param_2 == 3) {
        _Source = &DAT_100213b0 + iVar1 * 0x2c;
      }
      else if (param_2 == 7) {
        _Source = &DAT_100213b8 + iVar1 * 0x2c;
      }
      else if (param_2 == 0xb) {
        _Source = &DAT_100213bc + iVar1 * 0x2c;
      }
      else if (param_2 == 0x1001) {
        _Source = *(char **)(iVar1 * 0x2c + 0x100213ac);
      }
      else if (param_2 == 0x1002) {
        _Source = *(char **)(iVar1 * 0x2c + 0x100213b4);
      }
      else {
        if (param_2 != 0x1004) break;
        _Source = &DAT_100213c4 + iVar1 * 0x2c;
      }
      if ((_Source != (char *)0x0) && (0 < param_4)) {
        _strncpy(param_3,_Source,param_4 - 1);
        param_3[param_4 + -1] = '\0';
        return 1;
      }
      break;
    }
    if (param_1 < *(uint *)(&DAT_100213a0 + iVar1 * 0x2c)) {
      iVar2 = iVar1 + -1;
    }
    else {
      iVar3 = iVar1 + 1;
    }
  } while (iVar3 <= iVar2);
  iVar2 = GetLocaleInfoA(param_1,param_2,param_3,param_4);
  return iVar2;
}

