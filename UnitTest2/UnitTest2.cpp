#include "pch.h"
#include "CppUnitTest.h"
#include <vector>
#include "../PKR.Lab.3.3.rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace ListUnitTests
{
    TEST_CLASS(ListUnitTests)
    {
    private:
        std::vector<int> listToVector(Node* head) {
            std::vector<int> result;
            Node* current = head;
            while (current != nullptr) {
                result.push_back(current->data);
                current = current->next;
            }
            return result;
        }

    public:

        TEST_METHOD(TestRecursiveMethod)
        {
            Node* head = nullptr;
            Node* tail = nullptr;
            appendNode(head, tail, 10);
            appendNode(head, tail, 20);
            appendNode(head, tail, 10);

            insertAfterValueRecursive(head, tail, 10, 99);

            std::vector<int> expected = { 10, 99, 20, 10, 99 };
            Assert::IsTrue(expected == listToVector(head));
            Assert::AreEqual(99, tail->data); // Перевірка хвоста

            freeList(head, tail);
        }
    };
}
