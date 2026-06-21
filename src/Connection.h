// Thread-Safe Connection Pool Manager - Connection class
#ifndef CONNECTION_H
#define CONNECTION_H

class Connection {
private:
    int id;
public:
    Connection(int id);
    int getId() const;
    void executeQuery(int threadId);
}; // <--- Make sure this semicolon is here!

#endif // <--- This was missing and caused the crash!
