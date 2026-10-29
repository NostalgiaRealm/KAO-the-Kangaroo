/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100076eb FUN_100076eb
 * Signature and identifiers may be inferred. Body: 100076eb-10007744
 * Decompiler message: 
 */

void __cdecl FUN_100076eb(char *param_1)

{
  char cVar1;
  char cVar2;
  undefined *this;
  uint uVar3;
  undefined *puVar4;
  
  this = (undefined *)(int)*param_1;
  uVar3 = FUN_1000af97((uint)this);
  if (uVar3 != 0x65) {
    do {
      param_1 = param_1 + 1;
      if (DAT_10020a98 < 2) {
        uVar3 = (byte)PTR_DAT_10020aa4[*param_1 * 2] & 4;
        this = PTR_DAT_10020aa4;
      }
      else {
        puVar4 = (undefined *)0x4;
        uVar3 = FUN_1000af1a(this,(int)*param_1,4);
        this = puVar4;
      }
    } while (uVar3 != 0);
  }
  cVar2 = *param_1;
  *param_1 = DAT_10020a9c;
  do {
    param_1 = param_1 + 1;
    cVar1 = *param_1;
    *param_1 = cVar2;
    cVar2 = cVar1;
  } while (*param_1 != '\0');
  return;
}

