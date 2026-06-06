#include "Sequence.h"
#include <exception>

// --------------------------------------------
    // Khalid Weeks

    // Project 3

    // This file contains functions that allow the creation of a Sequence class in the 
    // form of a doubly linked list and assign or edit those objects.

    // Known problems: 
    // 
    // If both the clear() and the destructor code is present at the same time, the system seems to throw
    // an unknown error. There are no issues compiling if one or the other is commented out. They have the same code, so I'm not sure why they can't exist
    // at the same time.
    //
    // --------------------------------------------
    // New note: 
    // Destructor and clear() changes: I've limited the destructor from acting on already empty sequences and that seems to have fixed compile errors, but I don't
    // know if it properly destructs the sequence.
    // ---------------------------------------------
    //
    // The erase function is unfinished, I got stuck on the pointer manipulation for the deletion.
    // It currently only checks for the exception

// --------------------------------------------

// -------------------------------
//  Constructor: creates a sequence object of size sz
//  Returns: None
//  Parameters: sz (size_type) - size of the list
// -------------------------------
Sequence::Sequence( size_type sz )
{

numElts = sz;

if(sz < 0){
    throw exception();
}
// An empty list has no head or tail
if(sz == 0){
    head = NULL;
    tail = NULL;
}

if (sz > 0){
    // A head of the linked list is created and initialized to zero
    // then because the head is the only value so far it is also the tail.
    head = new SequenceNode(0);
    tail = head;
    
    // (sz-1) nodes are created, initialized to zero, and given a reference number.
    for (int i=0; i<(sz-1); i++){
        SequenceNode *newNode = new SequenceNode(0);
        newNode->referenceNumber = i+1;
        // Each new node becomes the tail of the list.
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

}

}
// -------------------------------
//  Copy Constructor: Copies a sequence's values into a new separate sequence
//  Returns: nothing
//  Parameters: s (const Sequence&) - sequence to be copied
// -------------------------------
Sequence::Sequence( const Sequence& s )
{   
    // If s is empty an an empty sequence is created and the head and tail is set to null;
    if(s.head == nullptr){
        head = nullptr;
        tail = nullptr;
    }
    else{
        // Else the head is a new node with s's head element.
        // otherNode is the next node after s's head.
        // current is the head of the copy sequence.

        // Local variables
        head = new SequenceNode(s.head->elt);
        SequenceNode* otherNode = s.head->next;
        SequenceNode* current = head;
        
        // While the otherNode does not equal null, the next node after current is a new
        // sequence node initialized with the otherNode's element.
        while(otherNode != NULL){
            current->next = new SequenceNode(otherNode->elt);
            // current becomes its next node and otherNode becomes its next node.
            current = current->next;
            otherNode = otherNode->next;
        }
    }
}
// -------------------------------
// Destructor: Destroys all items in the sequence and release the memory associated with the sequence
// Returns: None
// Parameters: None
// Known Bugs: If both this code block and the clear() code block exist at the same time
// the compiler gives and error. If one of either code blocks are commented out, the program compiles.
// --------------------------------
Sequence::~Sequence()
{   
    // If the sequence is not empty, proceed
    if(numElts != 0){
        // Local variables
        SequenceNode* current = head; // node to iterate through the sequence

        // while the current node is not null, a deletion node is set to the current node,
        // the current node is set to the next node,
        // the deletion node is deleted and the number of elements is reduced.
        while (current != NULL){

            SequenceNode* del = current->next;
            delete current;
            current = del;
            numElts--;
        }
    }
}

//-----------------------
// operator=: The current sequence is released and replaced by a (deep) copy of sequence (seq).
// Returns: A reference to the copied sequence is returned.
// Parameters: s (const Sequence&)
Sequence& Sequence::operator=( const Sequence& s )
{   // Local variable
    int count = 0; // count to update node reference numbers


    // if the head of the input sequence is null then the head and tail of the copy is null
    if(s.head == NULL){
        head = NULL;
        tail = NULL;
    }
    else{
        // Local variables
        head = new SequenceNode(s.head->elt); // the head is a new node with the input sequence head node's value
        SequenceNode* otherNode = s.head->next; // A node to track the rest of the nodes of the original sequence
        SequenceNode* current = head; // Node to iterate through the sequence

        while(otherNode != NULL){
            count++; 
            current->next = new SequenceNode(otherNode->elt); // Next node after head is a copy of the node after the head in s
            current = current->next; // current is set to the newly created node
            current->referenceNumber = count; // The node is given its reference number
            otherNode = otherNode->next; // the otherNode becomes the next node of s
        }
        tail = current; // current now is the last node, so it is also the tail
        return *this;
        
    }
    
}
// -----------------------------------
// operator[]: return a reference to the item at index position p
// Returns: return a reference to the item at index position p
// Parameters: position (size_type) - the position of node to be found
//------------------------------------
Sequence::value_type& Sequence::operator[]( size_type position )
{   
    // Local variables
    SequenceNode* current = head; // Head of the sequence

    //while current != null, if the reference number inside the current node == to the position
    // return current's element. Then set current to the next node.
    while (current != NULL){

        if(current->referenceNumber == position){
            return current->elt;
            break;
        } 
        current = current->next;
    }
    
}

// -----------------------------------
//  Push back: The value of an item is added to the end of a sequence.
//  returns: none
//  Parameters: value (const value_type&) - The value to be added
// -----------------------------------

void Sequence::push_back( const value_type& value )
{   
    // A new node is created and initialized with the input value
    SequenceNode* newNode = new SequenceNode(value);
    
    // if the sequence is empty then the new node becomes the head and tail.
    if(head == NULL){
        head = newNode;
        tail = newNode;
    }
    else{
        // else the tail->next points to the new node and the new node->prev points to the tail
        // The newNode's reference number is initialized as the tails reference number+1.
        // the new node becomes the tail and the number of elements increase.
        tail->next = newNode;
        newNode->prev = tail;
        newNode->referenceNumber = (tail->referenceNumber)++;
        tail = newNode;
        numElts++;
    }

    
}
// -----------------------------
// Pop back:  The item at the end of the sequence is deleted and size of the sequence is reduced by one.
// Returns: none
// Parameters: none
// -----------------------------

void Sequence::pop_back()
{   // if the sequence is empty, throw an exception
    if(numElts == 0){
        throw exception();
    }
    else{
        

    // Local variables
    SequenceNode* secondToLast = head; // Node to iterate through the sequence

    // While the next two nodes after secondToLast != NULL, secondToLast is equal to the next node;
    while(secondToLast->next->next != NULL){
        secondToLast = secondToLast->next;
    }
    // Delete the node after the secondToLast
    // Tail is set to the secondToLast, and tail's next pointer is set to NULL
    // Number of elements is subtracted from
    delete secondToLast->next;
    tail = secondToLast;
    tail->next = NULL;
    numElts--;
    }
    // If the head's next pointer points to NULL delete the head and set the head and tail pointers to NULL.
    // Decrease the number of elements
    if(head->next == NULL){
        delete head;
        head = NULL;
        tail = NULL;
        numElts--;
    }

    
}
// -----------------------------
// Insert: The value of item is inserted at position and the size of sequence is increased by one.
// Returns: none
// Parameters: Position (size_type) - The position where the node will be inserted
//             value (value_type) - The value to be inserted
// -----------------------------

void Sequence::insert( size_type position, value_type value )
{   
    // Local variable
    SequenceNode* newNode = new SequenceNode(value); // A new node is created with the value as its element

    // if the position is less than zero or the position is greater than the length, throw an exception
    if(position < 0 || position > tail->referenceNumber){
        throw exception();
    }

    // if the head is null and the position passed is 0, then the head is the new node.
    if(head == NULL && position == 0){
        head = newNode;
    }
    // if the the position is 0 and the sequence is not empty, then the current head's previous pointer points to the new node
    // then the new node's next pointer points to head and the new node becomes the head.
    if(position == 0){
        head->prev = newNode;
        newNode->next = head;
        head = newNode;

        numElts++; // number of elements is increased

        SequenceNode* current = head->next; // A sequence node is set to the next node after the head
        
        // while current != null, the refernce number is increased and current is set to the next node.
        while (current != NULL){
            current->referenceNumber++;
            current = current->next;
        }
    }
    else{
        // Local variable
        SequenceNode* current = head; // Current node to manipulate head
        SequenceNode* newNode = new SequenceNode(value); // new node
        
        // Finds the position where the new node will inserted, current will be the node that will be shifted back one
        for(int i=0; i<(position-1); i++){
            current = current->next;
        }

        if(current->next != NULL){

            // The new node's next pointer is set to the node after the current node
            newNode->next = current->next;

            // The new node's prev pointer is set to the current node
            newNode->prev = current;
            
            // current's next pointer is set to the new node
            current->next = newNode;
            
            // The node after the new node has its previous pointer point to the new node
            newNode->next->prev = newNode;
            
            // The new node has its reference number assigned
            newNode->referenceNumber = (newNode->prev->referenceNumber++);

            // The node that is shifted left has its reference number decreased
            current->referenceNumber--;

            
            SequenceNode* iterationNode = newNode->next; // Node used for iterating through the rest of the sequence after the inserted node
            
            // while the next node after the iteration node is not null, the reference number for each node is increased
            // and the iteration node is set to the next node
            while(iterationNode->next != NULL){
                iterationNode->referenceNumber++;
                iterationNode = iterationNode->next;
                
            }
        }
        else{
            // else current next points to the new node
            // The new node's previous pointer points to the current node
            // Then the new node's reference number is assigned and the number of elements is increased
            current->next = newNode;
            newNode->prev = current;
            newNode->referenceNumber = (newNode->prev->referenceNumber++);
            numElts++;
        }
    }
}

// -----------------------------
// Front: returns a reference to the first element of the sequence
// Returns: head element (valuetype&)
// Parameters: none
// -----------------------------

const Sequence::value_type& Sequence::front() const
{   
    // if number of elements is zero throw exception, else return head element
    if(numElts == 0){
        throw exception();
    }

    return head->elt;
}

// -----------------------------
// Back: returns a reference to the last element of the sequence
// Returns: tail element (valuetype&)
// Parameters: none
// -----------------------------
const Sequence::value_type& Sequence::back() const
{   
    // if the number of elements is zero throw exception else return the element of the tail
    if(numElts == 0){
        throw exception();
    }
    return tail->elt;
}

// -----------------------------
// empty: Confirms if a sequence is empty
// Returns: bool
// Parameters: none
// -----------------------------
bool Sequence::empty() const
{   
    //if the number of elements is zero then true is returned else false is returned
    if(numElts == 0){
        return true;
    }
    else{
        return false;
    }
}

// -----------------------------
// sixe: returns the size of the sequence
// Returns: numElts (size_type)
// Parameters: none
// -----------------------------
Sequence::size_type Sequence::size() const
{
    return numElts;
}

// -----------------------------
// Clear: deletes all nodes in a sequence and releases the memory associated with them
// Returns: None
// Parameters: none
// -----------------------------
void Sequence::clear()
{
    // Local variables
    SequenceNode* current = head; // node to iterate through the sequence

    // while the current node is not null, a deletion node is set to the current node,
    // the current node is set to the next node,
    // the deletion node is deleted and the number of elements is reduced.
    while (current != NULL){

        SequenceNode* del = current;

        current = current->next;

        delete del;
        numElts--;
    }
}

// -----------------------------
// Erase: The positions / items in the sequence at ( position ... (position + count - 1) ) are deleted.
// Returns: none
// Parameters: position (size_type) - The node that deletion starts after
//              count (size_type) - how many nodes will be deleted
//
// Known bugs: commented out code kept giving me a segementation fault
// -----------------------------
void Sequence::erase( size_type position, size_type count )
{   
    // if the position is less than zero or the (position+count)-1 is greater than the length,
    // throw an exception
    if(position < 0 || (position+count) - 1 > tail->referenceNumber){
        throw exception();
    }
    
    // Local variable
    SequenceNode* current = head;

    for(int i=0; i<position; i++){
            current = current->next;
        }
        
    //for(int i=0; i<count; i++){
        
        // if(current->next != NULL){
        //     SequenceNode* del = current->next;
        //     current->next = del->next;
        //     current-> = del->prev;
        //     delete del;
        //     numElts--;
        // }
        
        

    //}


}

// -----------------------------
// print: prints out the elements of each node in the sequence
// Returns: none
// Parameters: os (ostream&) - output stream
// -----------------------------

void Sequence::print(ostream& os) const{
    SequenceNode* current = head;

    os << "<";

        while (current != NULL){
        if(current->next == NULL){
            os << current->elt;
        }
        else{
            os << current->elt << ", ";
        }
    
        current = current->next;
    }

    os << ">";
}


// -----------------------------
// operator<<: Updated ostream object is returned
// Returns: os (ostream&)
// Parameters: os (ostream&) - output stream
//              s (sequence&) - sequence to be printed out
// -----------------------------
ostream& operator<<( ostream& os, Sequence& s )
{
    s.print(os);
    return os;
}