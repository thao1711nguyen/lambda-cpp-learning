#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <sstream>

#include "Task.hpp"
#include "TaskUtils.hpp"

int main() {
  const std::vector<std::string> names{
    "Spec Rev", "Parser", "Roadmap",
    "Fix CI", "UI Proto", "Metrics",
    "Sec Audit", "DB Mig", "Docs"
  };
  const std::vector<int> priorities{ 6, 9, 7, 8, 5, 6, 9, 8, 4 };
  const std::vector<double> times{ 1.0, 5.5, 2.5, 1.2, 3.0, 2.0, 4.0, 6.0, 1.5 };
  const std::vector<std::string> depts{
    "Product", "Engineering", "Product",
    "Engineering", "Design", "Data",
    "Security", "Engineering", "Product"
  };

  std::vector<int> idx(names.size());
  for (int i = 0; i < idx.size(); ++i) idx[i] = i;

  std::vector<Task> tasks(idx.size());
 
  std::cout << "== All ==" << std::endl;
  std::transform(idx.begin(), idx.end(), tasks.begin(), [&names, &priorities, &times, &depts](int i) {
    return Task(names[i], priorities[i], times[i], depts[i]);
  });
  for(Task task : tasks) {
    task.print();
  }

  std::cout << std::endl << "== Eng >2h ==" << std::endl;
  auto engLong = TaskUtils::filter(tasks, [](const Task& task) {
    if(task.getDepartment() == "Engineering" && task.getEstimatedTimeHours() > 2.0) {
      return true;
    } else {
      return false;
    };
  });
  for(const auto& task : engLong) {
    task.print();
  }


  double shortThreshold = 1.5;
  int newlyDoneCount = 0;
  std::cout << std::endl << "== Short Tasks Done ==" << std::endl;
  TaskUtils::forEach(tasks, [&shortThreshold, &newlyDoneCount](Task& task) {
    if(task.getEstimatedTimeHours() <= shortThreshold) {
      if(!task.isDone()) {
        task.setDone(true);
        newlyDoneCount+=1;
      };
    };
  });
  std::cout << "Marked " << newlyDoneCount << " short tasks done" << std::endl;


  std::cout << std::endl << "== Priority ↓ ==" << std::endl;
  TaskUtils::sort(tasks, [](const Task& a, const Task& b) {
    return (a.getPriority() > b.getPriority());
  });
  for(const auto& task : tasks) {
    task.print();
  }

  std::cout << std::endl << "== Renamed [HOT] ==" << std::endl;
  std::vector<Task> renamed = TaskUtils::apply(tasks, [](const Task& task) -> Task {
    std::stringstream tempName;
    if(task.getPriority() > 8) {
      tempName << "[HOT] ";
    };
    tempName << task.getName();
    return Task(tempName.str(), task.getPriority(), task.getEstimatedTimeHours(), task.getDepartment(), task.isDone());
  });
  for(const auto& task : renamed) {
    task.print();
  }


  std::cout << std::endl << "== Summary ==" << std::endl;
  auto summarize = [](const auto& list) {
    int totalTasks = list.size();
    int doneTasks = 0;
    double totalHours = 0;
    for(const auto& task : list) {
      if(task.isDone()) {
        doneTasks+=1;
        totalHours += task.getEstimatedTimeHours();
      };
    }
    std::cout << "Summary: " << totalTasks << ", " << doneTasks << " done, total est. time = " << totalHours << std::endl;
  };
  summarize(tasks);

  const std::string projectName = "Apollo";
  std::cout << std::endl << "== Project tag ==" << std::endl;
  auto showWithProject = [projectName](const Task& task) {
    std::cout << projectName << std::endl;
    task.print();
  };
  for(const auto& task : tasks) {
    showWithProject(task);
  }
  int doneCount = 0;
  auto countDone = [&doneCount](const Task& task) {
    if(task.isDone()) {
      doneCount++;
    }
  };
  for(const auto& task : tasks) {
    countDone(task);
  }
  std::cout << "Done: " << doneCount << std::endl;
  int flaggedCount=0;
  int priorityThreshold = 7;
  auto countAbove = [priorityThreshold, &flaggedCount](const Task& task) {
    if(task.getPriority() > priorityThreshold) {
      flaggedCount++;
    };
  };
  for(const auto& task : tasks) {
    countAbove(task);
  }
  std::cout << "Flagged > " << priorityThreshold << ": " << flaggedCount << std::endl;

  int batchId = 42;
  std::cout << std::endl << "== First 3 (batch) ==" << std::endl;
  auto showWithBatch = [msg="Batch-"+std::to_string(batchId)](const Task& task){
    std::cout << msg << " " << ": ";
    task.print();
  };
  for(int i=0; i<3; i++) {
    showWithBatch(tasks[i]);
  }
  std::vector<Task> engineerDept = TaskUtils::filter(tasks, [](const Task& task) {
    if(task.getDepartment() == "Engineering") {
      return true;
    } else {
      return false;
    };
  });
  std::cout << "Engineering: " << engineerDept.size() << std::endl;

  TaskUtils::forEach(tasks, [](Task& task) {
    std::stringstream tempName;
    tempName << task.getName();
    tempName << "(P" << task.getPriority() << ")";
    task.setName(tempName.str());
  });
  for(const auto& task : tasks){
    task.print();
  }
  

  return 0;
}
