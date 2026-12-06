#include"find.h"

uint8_t Find_Longest(const char *line1,uint8_t len1,const char *line2,uint8_t len2,uint8_t *pos)
{
	uint8_t longest_len = 0;
	uint8_t longest_i = 0;
	uint8_t i,j,k;
	for (i=0;i<len1;	i++)
	{
		for (j=0;j<len2;j++)
		{
			k=0;
			while(i+k<len1 && j+k<len2 && line1[i+k] == line2[j+k])
			{
				k++;
			}
			if (k>longest_len )
			{
				longest_len = k;
				longest_i = i;
			}
		}
	}
	*pos = longest_i;
	return longest_len ;
}
