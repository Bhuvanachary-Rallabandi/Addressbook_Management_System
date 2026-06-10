#include <stdio.h>
#include "file.h"
//-------save contacts--------//
void saveContactsToFile(AddressBook *addressBook) {

     // save file csv format
    FILE *fp = fopen("contact.csv", "w");//open file in write mode
    if (!fp) {
        printf("Error opening file for writing!\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(fp, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    fclose(fp);//close file
   
}

  //---------load contacts------//

void loadContactsFromFile(AddressBook *addressBook) {

    
    FILE *fp = fopen("contact.csv", "r");//open file in read mode
    if (!fp) {
        printf("No existing contacts found (file will be created later).\n");
        return;
    }

    while (fscanf(fp, "%49[^,],%14[^,],%49[^\n]\n",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) == 3) {
        addressBook->contactCount++;
    }

    fclose(fp);//close file
    
}


