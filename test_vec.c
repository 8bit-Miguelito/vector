#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#include "vec.h"

typedef struct strain
{
    // u_int64_t x; //16 bytes
    // u_int32_t y; //8 bytes
    char c; //1 byte
} strain;


bool test_init(void)
{
    printf("Testing vector construtor.\n");

    vector* v = vector_init(sizeof(int));
    if (v == NULL)
    {
        printf("Failure in dynamic vector allocation\n");
        return false;
    }

    int* test_ptr = get_array(v);
    if (test_ptr == NULL)
    {
        printf("Failure in data allocation.\n");
        return false;
    }


    size_t cap = get_cap(v);
    if (cap != 10)
    {
        printf("Expected cap: 10, Actual: %ld.\n", cap);
        return false;
    }

    destroy(v);

    return true;
}

bool test_sz(void)
{
    printf("Testing vector size function.\n");

    vector* v = vector_init(sizeof(int));
    if  (size(v) != 0)
    {
        printf("Incorrect size initialization.\n");
        return false;
    }

    int x = 10;
    push_back(v, &x, sizeof(int));
    if (size(v) != 1)
    {
        printf("Failure to incrememnt size after push_back.\n");
        return false;
    }

    pop(v);
    if (size(v) != 0)
    {
        printf("Failiure to decrement size after pop.\n");
        return false;
    }

    destroy(v);
    return true;
}

bool test_push(void)
{
    printf("Testing vector push function.\n");

    vector* v = vector_init(sizeof(int));
    int x = 10;
    int y = 20;
    int z = 30;

    push_back(v, &x, sizeof(int));
    push_back(v, &y, sizeof(int));
    push_back(v, &z, sizeof(int));

    int* p = get_array(v);
    if (p[0] != 10)
    {
        printf("Failure at first element push.\n");
        return false;
    }
    if (p[1] != 20)
    {
        printf("Failure at second element push.\n");
        return false;
    }
    if (p[2] != 30)
    {
        printf("Failure at third element push.\n");
        return false;
    }
    
    destroy(v);
    return true;
}

bool test_at(void)
{
    printf("Testing vector at function.\n");

    vector* v = vector_init(sizeof(int));
    int x = 10;
    int y = 20;
    int z = 30;

    push_back(v, &x, sizeof(int));
    push_back(v, &y, sizeof(int));
    push_back(v, &z, sizeof(int));

    int* ex = at(v, 0);
    int* why = at(v, 1);
    int* zee = at(v, 2);

    if (*ex != x)
    {
        printf("Expected value: 10, Actual: %d.\n",  *ex);
        return false;
    }
    if (*why != y)
    {
        printf("Expected value: 10, Actual: %d.\n",  *why);
        return false;
    }
    if (*zee != z)
    {
        printf("Expected value: 10, Actual: %d.\n",  *zee);
        return false;
    }

    destroy(v);
    return true;
}

bool test_pop(void)
{
    printf("Testing vector pop function.\n");
    vector* v = vector_init(sizeof(int));
    int x = 10;
    int y = 20;
    int z = 30;

    push_back(v, &x, sizeof(int));
    push_back(v, &y, sizeof(int));
    push_back(v, &z, sizeof(int));

    int* p1 = pop(v);
    int* p2 = pop(v);
    int* p3 = pop(v);

    if (*p1 != z)
    {
        printf("First pop failure.\n");
        printf("Exepcted: 30, Actual: %d\n", *p1);
        return false;
    }
    if (*p2 != y)
    {
        printf("Second pop failure.\n");
        printf("Exepcted: 20, Actual: %d\n", *p2);
        return false;
    }
    if (*p3 != x)
    {
        printf("Third pop failure.\n");
        printf("Exepcted: 10, Actual: %d\n", *p3);
        return false;
    }

    if (size(v) != 0)
    {
        printf("Size was not updated OR vector is not empty. Expected empty vector.\n");
        return false;
    }

    if(at(v, 0) != NULL || at(v, 1) != NULL || at(v, 2) != NULL)
    {
        printf("Indices are accessible. Expect NULL.\n");
        return false;
    }

    destroy(v);
    return true;

}

/*EDGE CASES*/

bool vector_null_push(void)
{
    vector* v = vector_init(sizeof(int));
    push_back(v, NULL, sizeof(int));

    int* ptr = get_array(v);

    if (ptr == NULL)
    {
        printf("Error: Function willingly accepted NULL data.\n");
        return false;
    }

    destroy(v);
    return true;
}

bool vector_pop_empty(void)
{
    vector* v = vector_init(sizeof(int));
    int* p = pop(v);

    if (p != NULL)
    {
        printf("Undefined behavior: attemp to pop empty vector");
        return false;
    }

    destroy(v);
    return true;
}

bool vector_cap_realloc(void)
{
    vector* v = vector_init(sizeof(int));
    int x = 0;
    for(int i = 0; i < 200; i++)
    {
        push_back(v, &x, sizeof(int));
    }

    if (320 != get_cap(v))
    {
        printf("vector capacity resizing failed.\n");
        return false;
    }

    destroy(v);
    return true;
}

bool null_vector(void)
{
    vector* v = NULL;
    if (NULL != at(v, 100))
    {
        printf("at function does not handle unitialized vector.\n");
        return false;
    }   

    if (0 != size(v))
    {
        printf("size unction does not handle unitialized vector.\n");
        return false;
    }

    if (NULL != pop(v))
    {
        printf("pop unction does not handle unitialized vector.\n");
        return false;
    }

    int x = 10;
    if (false != push_back(v, &x, sizeof(int)))
    {
        printf("push_back unction does not handle unitialized vector.\n");
        return false;
    }

    destroy(v); //There should be no free attempt. Check ASAN report!
    v = vector_init(sizeof(int));

    destroy(v);

    return true;   
}

bool incorrect_type(void)
{
    vector* v = vector_init(sizeof(char));

    for (int i = 0; i < 20; i++)
    {
        if (push_back(v, &i, sizeof(int)))
        {
            printf("vector allowed incorrect type push.\n");
            return false;
        }
    }

    char a = 'a';
    if (push_back(v, &a, sizeof(int)))
    {
        printf("correct data-wrong size.\n");
        return false;
    }
    
    int b = 1;
    if (push_back(v, &b, sizeof(char)))
    {
        printf("incorrect data-correct size.\n");
        //This is expected. Without manual polymorphism
        //We can lie to the function by pushing the wrong int
    }

    destroy(v);
    return true;
}

bool edgeCases(void)
{
    if  (!vector_null_push())
    {
        printf("vector push function accepts NULL data.\n");
        return false;
    }

    if (!vector_pop_empty())
    {
        printf("vector attempts a pop on an empty vector.\n");
        return false;
    }

    if (!vector_cap_realloc())
    {
        printf("vector does not allocate more space when capacity is reached.\n");
        return false;
    }

    if (!null_vector())
    {
        printf("vector methods failed handle uninitialized vectors.\n");
        return false;
    }

    if (!incorrect_type())
    {
        printf("vector failed to handle incorrect type push.\n");
        return false;
    }

    return true;
}

bool coreTests(void)
{
    if (!test_init())
    {
        printf("vector_init function failed\n");
        return false;
    }

    if (!test_sz())
    {
        printf("size function failed\n");
        return false;
    }
    
    if(!test_push())
    {
        printf("push_back function failed.\n");
        return false;
    }
    
    if(!test_at())
    {
        printf("at function failed.\n");
        return false;
    }

    if(!test_pop())
    {
        printf("pop function failed.\n");
        return false;
    }

    return true;
}

int main(void)
{
    printf("CORE CASES\n");
    if (coreTests())
    {
        printf("All core tests passed!\n");
    }

    printf("\nEDGE CASES\n");
    if (edgeCases())
    {
        printf("All edge cases passed!\n");
    }

    return 0;
}