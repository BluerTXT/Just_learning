#include "../headers/CoursePr13.h"

struct Course
{
	std::string course_name;
	std::string teacher_name;
	int hours;
	bool exam_with_grade;
};

struct Node {
	Course data;
	Node* next;
};

//Добавление списка
void pushFront(Node*& head, Course course) {
	Node* newNode = new Node;
	newNode->data = course;
	newNode->next = head;
	head = newNode;
}

//Функция вывода списка на экран
void printList(Node* head) {
	if (head == nullptr) {
		std::cout << "Список пуст." << std::endl;
		return;
	}

	Node* current = head;
	int index = 1;
	std::cout << "Список курсов:\n" << std::endl;

	while (current != nullptr) {
		std::cout << index++ << ". " << current->data.course_name
			<< " | Преподаватель: " << current->data.teacher_name
			<< " | Часы: " << current->data.hours
			<< " | Зачёт c оценкой: " << (current->data.exam_with_grade ? "Да" : "Нет")
			<< std::endl;
		current = current->next;
	}
}

//Функция полного удаления списка из памяти
void deleteList(Node*& head) {
	while (head != nullptr) {
		Node* temp = head;
		head = head->next;
		delete temp;
	}
}

//Индивидуальное задание
void printQualifiedCourses(Node* head) {
	Node* current = head;
	int count = 0;

	std::cout << "\nКурсы длительностью более 72 часов с зачётом:\n" << std::endl;

	while (current != nullptr) {
		if (current->data.hours > 72 && current->data.exam_with_grade) {
			std::cout << count + 1 << ". " << current->data.course_name
				<< " | Преподаватель: " << current->data.teacher_name
				<< " | Часы: " << current->data.hours << std::endl;
			count++;
		}
		current = current->next;
	}

	if (count == 0) {
		std::cout << "Нет курсов, удовлетворяющих условиям." << std::endl;
	}
}

int main()
{
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);

	//Создание списка (4-5 элементов)
	Node* head = nullptr;
	Course course1 = { "Ядерная физика", "Иванов И.И.", 75, true };
	pushFront(head, course1);
	Course course2 = { "Высшая математика", "Петров П.П.", 64, true };
	pushFront(head, course2);
	Course course3 = { "Программирование", "Сидоров С.С.", 80, true };
	pushFront(head, course3);
	Course course4 = { "Биохимия", "Алексеев А.А.", 56, false };
	pushFront(head, course4);
	Course course5 = { "Морфология", "Кузнецов К.К.", 78, true };
	pushFront(head, course5);

	std::cout << "=== Список курсов ===" << std::endl;
	printList(head);

	std::cout << "\n=== Индивидуальное задание ===" << std::endl;
	std::cout << "Вывод курсов длительностью более 72 часов с зачётом:" << std::endl;
	printQualifiedCourses(head);

	deleteList(head);

	return 0;
}
